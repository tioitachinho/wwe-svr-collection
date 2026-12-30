// WWE SmackDown vs. Raw Collection - catalogo das opcoes reais dos ports (ver wwe_settings.h)
#include "wwe_settings.h"
#include "util.h"
#include "i18n.h"
#include <algorithm>
#include <cmath>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <sys/stat.h>

namespace wwe {
namespace {

struct State {
    std::string path, backend;            // arquivo TOML e API grafica gravada no Collection.ini
    long long stamp = -1;                 // mtime+tamanho do arquivo lido
    std::map<std::string, std::string> file, pending;
};
std::map<int, State> g_state;

long long file_stamp(const std::string &path)
{
    struct _stat64 st{};
    if (_wstat64(widen(path).c_str(), &st) != 0) return -2;
    return (long long)st.st_mtime * 1000003LL + st.st_size;
}

std::string trim(std::string s)
{
    const auto a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return {};
    const auto b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// toml_kv do launcher do SvR 2011 (MIT): "chave = valor", comentario fora de aspas descartado.
bool toml_kv(const std::string &line, std::string &key, std::string &val)
{
    const auto eq = line.find('=');
    if (eq == std::string::npos) return false;
    key = trim(line.substr(0, eq));
    if (key.empty() || key[0] == '#' || key[0] == '[') return false;
    std::string v = line.substr(eq + 1);
    bool quoted = false;
    for (size_t i = 0; i < v.size(); ++i) {
        if (v[i] == '"') quoted = !quoted;
        else if (v[i] == '#' && !quoted) { v.resize(i); break; }
    }
    val = trim(v);
    return true;
}

std::vector<std::string> split_lines(const std::string &text)
{
    std::vector<std::string> lines;
    size_t at = 0;
    while (at < text.size()) {
        size_t end = text.find('\n', at);
        if (end == std::string::npos) end = text.size();
        std::string line = text.substr(at, end - at);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
        at = end + 1;
    }
    return lines;
}

Option row(const char *key, const char *label, int tab, int group, std::vector<std::string> choices,
           std::vector<std::string> values, const char *def, const char *tip, int checkOn = -1)
{
    Option o;
    o.key = key; o.label = label; o.tab = tab; o.group = group;
    o.choices = std::move(choices); o.values = std::move(values); o.def = def; o.tip = tip; o.checkOn = checkOn;
    return o;
}

const std::vector<std::string> kOnOff = { "Desligado (nítido)", "Ligado (original)" };

// 2007-2010: as linhas de settings_menu.h (Rows / Apply), na mesma ordem e com os mesmos valores.
std::vector<Option> legacy(int year)
{
    std::vector<Option> v;
    // EXIBICAO
    v.push_back(row("fullscreen", "Exibição", 0, 0, { "Tela cheia", "Janela" }, { "true", "false" }, "true",
                    "Alterna entre tela cheia e janela."));
    v.push_back(row("bd_aspect_ratio", "Formato da tela", 0, 0,
                    { "16:9 (original)", "16:10 (experimental)", "21:9 (experimental)", "32:9 (experimental)", "Esticar para preencher" },
                    { "5", "2", "3", "4", "6" }, "5",
                    "16:10, 21:9 e 32:9 são experimentais e preenchem a tela inteira. Esticar estica a imagem 16:9."));
    v.push_back(row("svr_60fps", "Taxa de quadros", 0, 1, { "60 fps", "30 fps (original)" }, { "true", "false" }, "true",
                    "60 fps usa o próprio modo de 60 fps do jogo. Vale a partir da próxima tela ou partida."));
    v.push_back(row("svr_fps_counter", "Contador de FPS", 0, 1, { "Mostrar", "Ocultar" }, { "true", "false" }, "true",
                    "A taxa de quadros no canto da tela. F2 também mostra ou oculta."));
    // GRAFICOS
    v.push_back(row("@backend", "API gráfica", 1, 0, { "Automática (recomendada)", "Direct3D 12", "Vulkan" },
                    { "default", "d3d12", "vulkan" }, "default",
                    "Automática usa Direct3D 12 no Windows. Se a imagem ficar errada ou lenta, experimente a outra."));
    v.push_back(row("svr_render_scale", "Resolução", 1, 0,
                    { "Automática (recomendada)", "480p (PCs modestos)", "720p (original)", "1080p", "1440p", "4K", "8K" },
                    { "0", "480", "1", "1080", "2", "3", "6" }, "0",
                    "O jogo renderiza nesta resolução e escala para a tela. Vale na próxima vez que o jogo abrir."));
    if (year != 2007)   // (sem esta linha no menu F1 do 2007)
    v.push_back(row("svr_edge_blur", "Desfoque de bordas", 1, 1, kOnOff, { "false", "true" }, "false",
                    "O antisserrilhamento do próprio jogo desfoca as bordas. Desligado mantém a imagem nítida.", 1));
    v.push_back(row("svr_depth_of_field", "Desfoque de fundo", 1, 1, kOnOff, { "false", "true" }, "false",
                    "Profundidade de campo: o jogo desfoca a plateia e a arena atrás dos lutadores.", 1));
    // CONTROLES
    v.push_back(row("svr_controllers_shared", "Controles", 2, 0, { "Jogadores separados", "Todos no jogador 1" },
                    { "false", "true" }, year == 2009 ? "true" : "false",
                    "Jogadores separados: cada controle é um jogador. Todos no jogador 1: qualquer controle comanda o jogador 1."));
    v.push_back(row("mnk_mode", "Controles pelo teclado", 2, 1, { "Ligado", "Desligado" }, { "true", "false" }, "true",
                    "O teclado funciona como um controle (redefina as teclas com F4 no jogo). Ainda não testado pelo port.", 0));
    // JOGABILIDADE
    if (year == 2007)   // (language.cpp do port: o texto do disco, misc.pac, so tem ingles e italiano)
        v.push_back(row("user_language", "Idioma", 3, 0, { "English", "Italiano" },
                        { "1", "6" }, "1", "O idioma dos textos e menus (a narração continua em inglês). Muda quando o jogo reinicia."));
    else if (year == 2008)
        v.push_back(row("user_language", "Idioma", 3, 0, { "English", "Español", "Deutsch", "Italiano" },
                        { "1", "5", "3", "6" }, "1", "O idioma dos textos e menus (a narração continua em inglês). Muda quando o jogo reinicia."));
    else
        v.push_back(row("user_language", "Idioma", 3, 0, { "English", "Español", "Français", "Deutsch", "Italiano" },
                        { "1", "5", "4", "3", "6" }, "1", "O idioma dos textos e menus (a narração continua em inglês). Muda quando o jogo reinicia."));
    v.push_back(row("svr_unlock_all", "Desbloquear tudo", 3, 0, { "Desligado", "Ligado" }, { "false", "true" }, "false",
                    "Libera lutadores, arenas e itens. Recompensas ganhas enquanto estiver ligado não são salvas.", 1));
    v.push_back(row("svr_high_priority", "Prioridade da CPU", 3, 1, { "Normal", "Alta (PCs ocupados ou modestos)" },
                    { "false", "true" }, "false", "Alta dá preferência ao jogo quando outros programas disputam o processador."));
    v.push_back(row("svr_check_updates", "Procurar atualizações", 3, 1, { "Ao abrir o jogo", "Desligado" },
                    { "true", "false" }, "true", "Ao abrir, o port consulta se há uma versão nova. Nada é baixado sem confirmação."));
    // As linhas novas das versoes 3.0 (2008, 2010) e 4.0 (2009) do port: settings_menu.h "Intros" e a pagina Controls
    // (keyboard_setup.h, pad_icons.cpp). Uma versao anterior do port ignora as chaves que nao conhece.
    v.push_back(row("svr_skip_intros", "Introduções", 3, 0, { "Ligadas (original)", "Pular para a tela de título" },
                    { "false", "true" }, "false",
                    "O que o jogo mostra ao abrir: a tela legal e o vídeo de logotipos, ou direto a tela de título. "
                    "Vale na próxima abertura (versão nova do port)."));
    v.push_back(row("svr_button_prompts", "Ícones de botões", 2, 0, { "Automático", "Xbox", "PlayStation", "Teclado" },
                    { "0", "1", "2", "3" }, "0",
                    "Os botões que aparecem nos avisos do jogo. Automático: os do controle em uso (PlayStation para DualShock "
                    "e DualSense, teclas para o teclado). Versão nova do port."));
    v.push_back(row("mnk_mouse", "Mouse no analógico direito", 2, 1, { "Ligado", "Desligado" }, { "true", "false" }, "false",
                    "Com os controles pelo teclado, o mouse move o analógico direito.", 0));
    v.push_back(row("mnk_sensitivity", "Sensibilidade do mouse", 2, 1, { "0,5", "0,75", "1 (padrão)", "1,5", "2", "3" },
                    { "0.5", "0.75", "1.0", "1.5", "2.0", "3.0" }, "1.0", "A velocidade do mouse no analógico direito."));
    // AUDIO
    v.push_back(row("audio_mute", "Som", 4, 0, { "Ligado", "Mudo" }, { "false", "true" }, "false",
                    "Silencia todo o som do jogo."));
    return v;
}

// 2011: as opcoes das abas Settings e Play do launcher nativo (svr2011_launcher.c: a criacao dos controles, settings_load
// e settings_save), com as mesmas chaves e os mesmos valores. As opcoes que o launcher grava em varias chaves (modo de
// exibicao, tamanho da janela, resolucao de renderizacao, escalonamento, antisserrilhamento, sobreposicao) gravam todas.
// O launcher nativo grava as 47 chaves a cada SAVE; aqui so as alteradas, e as demais ficam como estavam no arquivo.
Option row2011(const char *key, const char *en, const char *label, int tab, int group, std::vector<std::string> choices,
               std::vector<std::string> values, const char *def, const char *tip, int checkOn = -1,
               std::vector<std::string> extra = {})
{
    Option o = row(key, label, tab, group, std::move(choices), std::move(values), def, tip, checkOn);
    o.en = en;
    o.extra = std::move(extra);
    return o;
}

// res_add: a escala que o launcher grava com o tamanho da janela.
std::string window_value(int w, int h)
{
    return std::to_string(w) + "|" + std::to_string(h) + "|" + std::to_string(h <= 720 ? 1 : h <= 1440 ? 2 : 3);
}

std::vector<Option> svr2011()
{
    std::vector<Option> v;
    // EXIBICAO - TELA
    v.push_back(row2011("fullscreen", "Mode", "Modo", 0, 0,
                        { "Janela", "Tela cheia", "Tela cheia (exclusiva)" }, { "false|false", "true|false", "true|true" },
                        "false|false", "Janela, tela cheia sem borda ou tela cheia exclusiva.", -1, { "fullscreen_exclusive" }));
    {
        // res_list_build usa os modos do monitor; aqui, os tamanhos comuns e o da tela atual
        std::vector<std::pair<int, int>> sizes = { { 1280, 720 }, { 1366, 768 }, { 1600, 900 }, { 1920, 1080 },
                                                   { 2560, 1440 }, { 3840, 2160 } };
        const int dw = GetSystemMetrics(SM_CXSCREEN), dh = GetSystemMetrics(SM_CYSCREEN);
        if (dw >= 854 && dh >= 480 && std::find(sizes.begin(), sizes.end(), std::make_pair(dw, dh)) == sizes.end())
            sizes.push_back({ dw, dh });
        std::sort(sizes.begin(), sizes.end());
        std::vector<std::string> choices, values;
        for (auto [w, h] : sizes) {
            std::string t = std::to_string(w) + " × " + std::to_string(h);
            if (w == 1280 && h == 720) t += "  (o do console)";
            if (w == 3840 && h == 2160) t += "  (4K)";
            choices.push_back(t);
            values.push_back(window_value(w, h));
        }
        v.push_back(row2011("window_width", "Window size", "Tamanho da janela", 0, 0, choices, values,
                            "1280|720|1", "O tamanho da janela do jogo. Em tela cheia, o jogo usa a tela inteira.", -1,
                            { "window_height", "resolution_scale" }));
    }
    // EXIBICAO - TAXA DE QUADROS
    v.push_back(row2011("frame_rate", "Frame rate", "Taxa de quadros", 0, 1, { "30 FPS", "60 FPS" }, { "30", "60" }, "60",
                        "O máximo de quadros por segundo. O jogo roda na velocidade normal com qualquer um."));
    v.push_back(row2011("perf_overlay", "Overlay", "Sobreposição", 0, 1, { "Desligada", "FPS (F2)", "Completa (F2)" },
                        { "0|false", "1|true", "2|true" }, "1|true",
                        "As informações de desempenho no canto da tela. F2 também mostra ou oculta.", -1, { "show_fps" }));
    // GRAFICOS - QUALIDADE
    v.push_back(row2011("gpu_backend", "Graphics API", "API gráfica", 1, 0,
                        { "Automática (Direct3D 12 recomendado)", "Vulkan", "Direct3D 11 (GPUs mais antigas)" },
                        { "\"any\"", "\"vulkan\"", "\"d3d11\"" }, "\"any\"",
                        "Automática usa Direct3D 12. Vulkan e Direct3D 11 são alternativas se a imagem ficar errada ou lenta."));
    v.push_back(row2011("native_max_scale", "Render resolution", "Resolução de renderização", 1, 0,
                        { "Automática (segue a janela)", "360p", "480p", "720p (Xbox 360)", "900p", "1080p", "1440p",
                          "2160p (4K)", "2880p", "4320p (8K)" },
                        { "8|1.0000|0", "1|0.5000|0", "1|0.6667|0", "1|1.0000|0", "2|1.0000|900", "2|1.0000|1080",
                          "2|1.0000|0", "3|1.0000|0", "4|1.0000|2880", "6|1.0000|4320" },
                        "4|1.0000|0", "O jogo desenha nesta resolução e escala para a janela. Também no jogo: GRAPHICS.", -1,
                        { "native_render_scale", "native_scene_height" }));
    v.push_back(row2011("native_upscale", "Upscaling", "Escalonamento", 1, 0,
                        { "Desligado", "FSR 1 Qualidade ultra", "FSR 1 Qualidade", "FSR 1 Equilibrado", "FSR 1 Desempenho",
                          "FSR 2 Qualidade ultra (exp.)", "FSR 2 Qualidade (exp.)", "FSR 2 Equilibrado (exp.)",
                          "FSR 2 Desempenho (exp.)" },
                        { "\"off\"|1", "\"fsr1\"|0", "\"fsr1\"|1", "\"fsr1\"|2", "\"fsr1\"|3", "\"fsr2\"|0", "\"fsr2\"|1",
                          "\"fsr2\"|2", "\"fsr2\"|3" },
                        "\"off\"|1", "AMD FSR no lugar da resolução de renderização. O FSR 2 é experimental e não funciona "
                        "com Direct3D 11. O DLSS continua no launcher nativo.", -1, { "native_upscale_quality" }));
    v.push_back(row2011("native_aa", "Anti-aliasing", "Antisserrilhamento", 1, 0,
                        { "Desligado", "2x (4 amostras)", "3x (9 amostras)", "4x (16 amostras)" },
                        { "1|false", "2|true", "3|true", "4|true" }, "1|false",
                        "Suaviza as bordas serrilhadas. Níveis mais altos pesam mais na placa de vídeo.", -1, { "native_2x_msaa" }));
    v.push_back(row2011("native_texture_quality", "Textures", "Texturas", 1, 0,
                        { "Alta", "Média (metade do tamanho)", "Baixa (um quarto do tamanho)" },
                        { "\"high\"", "\"medium\"", "\"low\"" }, "\"high\"",
                        "Texturas menores, tiradas das próprias versões reduzidas do jogo, usam menos memória de vídeo."));
    // GRAFICOS - DETALHES
    v.push_back(row2011("vsync", "VSync (no tearing)", "VSync (sem cortes na imagem)", 1, 1, { "Ligado", "Desligado" },
                        { "true", "false" }, "true", "Sincroniza os quadros com o monitor.", 0));
    v.push_back(row2011("native_prepare_pipelines", "Prepare graphics (no stutter)", "Preparar gráficos (sem travadas)", 1, 1,
                        { "Ligado", "Desligado" }, { "true", "false" }, "true",
                        "Prepara os gráficos antes de jogar, para não travar na primeira vez que algo aparece.", 0));
    v.push_back(row2011("native_light_beams", "Light beams", "Feixes de luz", 1, 1, { "Ligado", "Desligado" },
                        { "true", "false" }, "true",
                        "Os feixes de luz, os reflexos e os flashes de câmera da arena. Também no jogo: ADV. GRAPHICS.", 0));
    {
        std::vector<std::string> choices, values;
        for (int i = 50; i <= 200; i += 10) { choices.push_back(std::to_string(i) + "%"); values.push_back(std::to_string(i)); }
        v.push_back(row2011("arena_brightness", "Arena light", "Luz da arena", 1, 1, choices, values, "100",
                            "O brilho das luzes das arenas. 100% é o do jogo original."));
    }
    // CONTROLES - CONTROLE
    v.push_back(row2011("input_backend", "Controller API", "API do controle", 2, 0,
                        { "XInput (controles Xbox)", "SDL (outros controles)" }, { "\"xinput\"", "\"sdl\"" }, "\"xinput\"",
                        "XInput atende controles Xbox. SDL atende outros controles."));
    v.push_back(row2011("vibration", "Controller vibration", "Vibração do controle", 2, 0, { "Ligada", "Desligada" },
                        { "true", "false" }, "true", "Desligada, nenhum controle vibra. Também no jogo: OPTIONS > CONTROLS.", 0));
    // JOGABILIDADE - JOGO
    v.push_back(row2011("user_language", "Language", "Idioma", 3, 0,
                        { "English", "Français (francês)", "Deutsch (alemão)", "Español (espanhol)", "Italiano (italiano)" },
                        { "1", "4", "3", "5", "6" }, "1", "Menus e textos (a narração continua em inglês). Também no jogo: GRAPHICS."));
    v.push_back(row2011("unlock_everything", "Everything unlocked (DLC stays)", "Tudo desbloqueado (o DLC fica)", 3, 0,
                        { "Ligado", "Desligado" }, { "true", "false" }, "true",
                        "Libera lutadores, arenas e itens. O conteúdo baixável continua disponível.", 0));
    v.push_back(row2011("infinite_finishers", "Infinite finishers", "Finalizadores infinitos", 3, 0, { "Ligado", "Desligado" },
                        { "true", "false" }, "false",
                        "Um finalizador não gasta o medidor. Só fora do online. Também no jogo: OPTIONS > CPU.", 0));
    v.push_back(row2011("match_camera", "Camera", "Câmera", 3, 0, { "Normal", "Distante", "Próxima", "Alta", "Baixa", "Rampa" },
                        { "0", "1", "2", "3", "4", "5" }, "0",
                        "A câmera das lutas. Durante a luta: BACK + R3 ou F4. Também no jogo: GRAPHICS > MATCH CAMERA."));
    v.push_back(row2011("skip_intros", "Skip intros", "Pular introduções", 3, 0, { "Ligado", "Desligado" },
                        { "true", "false" }, "false", "Pula os vídeos de abertura do jogo.", 0));
    v.push_back(row2011("skip_training", "Skip practice ring", "Pular ringue de treino", 3, 0, { "Ligado", "Desligado" },
                        { "true", "false" }, "false", "Vai direto ao menu, sem passar pelo ringue de treino.", 0));
    v.push_back(row2011("fast_loads", "Faster loading screens (animations speed up)",
                        "Telas de carregamento mais rápidas", 3, 0, { "Ligado", "Desligado" }, { "true", "false" }, "false",
                        "As telas de carregamento ficam mais rápidas (as animações aceleram).", 0));
    // JOGABILIDADE - SISTEMA
    v.push_back(row2011("process_priority", "High CPU priority (helps on busy or weak PCs)", "Alta prioridade de CPU", 3, 1,
                        { "Ligado", "Desligado" }, { "1", "0" }, "0",
                        "Ajuda em PCs ocupados ou fracos: dá preferência ao jogo quando outros programas disputam o processador.", 0));
    // As opcoes que so existiam nas paginas GRAPHICS / ADV. GRAPHICS / CPU do proprio jogo (port/src/graphics_page.cpp,
    // SaveSetting: o mesmo svr2011.toml). Padroes: os REXCVAR_DEFINE do port.
    v.push_back(row2011("full_speed", "Full speed", "Velocidade total", 0, 1, { "Ligada", "Desligada (como no Xbox 360)" },
                        { "true", "false" }, "true",
                        "Ligada: o jogo mantém a velocidade normal quando os quadros caem. Desligada: um passo por quadro, como no Xbox 360."));
    v.push_back(row2011("unlock_30fps", "Entrance frame rate", "Taxa de quadros das entradas", 0, 1, { "60 FPS", "30 FPS (original)" },
                        { "true", "false" }, "true", "Entradas e cenas a 60 fps, ou a 30 como no Xbox 360 (metade do trabalho)."));
    v.push_back(row2011("native_shadows", "Shadow quality", "Qualidade das sombras", 1, 0, { "Desligadas", "Baixa", "Média", "Alta" },
                        { "false|1.0", "true|0.25", "true|0.5", "true|1.0" }, "true|1.0",
                        "As sombras em tempo real nos lutadores e em volta deles. Baixa e média: mais suaves e mais leves.", -1,
                        { "native_shadow_size" }));
    v.push_back(row2011("arena_crowd", "Crowd density", "Densidade da plateia", 1, 0,
                        { "Automática", "Baixa (sem plateia)", "Média", "Alta" }, { "\"auto\"", "\"off\"", "\"medium\"", "\"on\"" },
                        "\"auto\"", "Quanto público aparece nas arenas. Vale na próxima vez que o jogo abrir."));
    v.push_back(row2011("native_scale_effects", "Effect detail", "Detalhe dos efeitos", 1, 0, { "Alto", "Normal (como no Xbox 360)" },
                        { "true", "false" }, "true",
                        "Alto: sombras, reflexos e brilho na resolução de renderização. Normal: no tamanho do Xbox 360, mais leve."));
    v.push_back(row2011("native_mat_fix", "Ring mat", "Lona do ringue", 1, 0, { "Lisa", "Original" }, { "true", "false" }, "true",
                        "Lisa: a lona sem as fileiras de manchas de luz da arte original. Original: como no Xbox 360."));
    v.push_back(row2011("native_widescreen", "Wide screens", "Telas largas", 1, 0, { "Largura total", "16:9" }, { "true", "false" }, "true",
                        "Em telas mais largas que 16:9, as lutas ocupam a largura toda (os menus ficam em 16:9)."));
    v.push_back(row2011("depth_of_field", "Depth of field", "Profundidade de campo", 1, 1, { "Ligada", "Desligada" },
                        { "true", "false" }, "true", "Planos abertos desfocam o que está fora de foco. Desligada: o ringue todo fica nítido.", 0));
    v.push_back(row2011("motion_blur", "Motion blur", "Desfoque de movimento", 1, 1, { "Ligado", "Desligado" },
                        { "true", "false" }, "true", "Desfoque e rastros em golpes rápidos e replays.", 0));
    v.push_back(row2011("soft_filter", "Soft filter", "Filtro suave", 1, 1, { "Ligado (Xbox 360)", "Desligado" },
                        { "true", "false" }, "false", "O filtro de suavização do jogo para 720p: desfoca planos abertos em resoluções maiores.", 0));
    v.push_back(row2011("replays", "Replays", "Replays", 3, 0, { "Ligados", "Desligados" }, { "true", "false" }, "true",
                        "Replays instantâneos depois dos finalizadores e os melhores momentos no fim da luta.", 0));
    v.push_back(row2011("caw_no_limits", "CAW limits", "Limites do CAW", 3, 0, { "Sem limites", "Originais" }, { "true", "false" }, "true",
                        "Sem limites: o editor de lutadores (CAW) aceita mais peças e camadas que o original."));
    {
        const std::vector<std::string> lv = { "Automática", "Fácil", "Normal", "Difícil", "Lendária" }, vv = { "-1", "0", "1", "2", "3" };
        v.push_back(row2011("cpu_damage_level", "Damage", "Dano da CPU", 3, 2, lv, vv, "-1",
                            "O dano como naquela dificuldade. Automática: a dificuldade da luta. Online valem as opções do anfitrião."));
        v.push_back(row2011("cpu_pin_level", "Pin kick-out", "Saída do pin da CPU", 3, 2, lv, vv, "-1",
                            "A saída da contagem como naquela dificuldade (Lendária: a janela mais curta). Automática: a dificuldade da luta."));
        v.push_back(row2011("cpu_momentum_level", "Momentum", "Momentum da CPU", 3, 2, lv, vv, "-1",
                            "As taxas de momentum e fôlego como naquela dificuldade. Automática: a dificuldade da luta."));
    }
    v.push_back(row2011("show_ping", "Ping", "Mostrar o ping", 3, 3, { "Ligado", "Desligado" }, { "true", "false" }, "true",
                        "Lutas online: o atraso até os outros jogadores, no canto superior direito.", 0));
    v.push_back(row2011("p2p_port_mapping", "Router port", "Abrir a porta no roteador", 3, 3, { "Ligado", "Desligado" },
                        { "true", "false" }, "true",
                        "Online: o roteador abre a porta do jogo enquanto você joga (UPnP), para jogadores distantes conectarem direto.", 0));
    // AUDIO - SAIDA
    v.push_back(row2011("audio_backend", "Audio output", "Saída de áudio", 4, 0, { "XAudio2 (recomendado)", "SDL" },
                        { "\"xaudio2\"", "\"sdl\"" }, "\"xaudio2\"",
                        "XAudio2 usa 5.1 em sistemas surround e estéreo nos demais. SDL é a alternativa."));
    v.push_back(row2011("audio_mute", "Mute", "Mudo", 4, 0, { "Ligado", "Desligado" }, { "true", "false" }, "false",
                        "Silencia todo o som do jogo.", 0));
    return v;
}

const std::vector<Option> &all(int year)
{
    static std::map<int, std::vector<Option>> cache;
    auto &list = cache[year];
    if (list.empty()) {
        list = year == 2011 ? svr2011() : legacy(year);
        // 2008-2010: o nome de cada linha no menu F1 do port (settings_menu.h, Rows)
        static const std::map<std::string, const char *> kEn = {
            { "fullscreen", "Display" }, { "bd_aspect_ratio", "Screen shape" }, { "svr_60fps", "Frame rate" },
            { "svr_fps_counter", "FPS counter" }, { "@backend", "Graphics API" }, { "svr_render_scale", "Resolution" },
            { "svr_edge_blur", "Edge blur" }, { "svr_depth_of_field", "Background blur" },
            { "svr_controllers_shared", "Controllers" }, { "mnk_mode", "Keyboard controls" },
            { "user_language", "Language" }, { "svr_unlock_all", "Unlock everything" },
            { "svr_high_priority", "CPU priority" }, { "svr_check_updates", "Check for updates" }, { "audio_mute", "Sound" },
            { "svr_skip_intros", "Intros" }, { "svr_button_prompts", "Button prompts" }, { "mnk_mouse", "Mouse (right stick)" },
            { "mnk_sensitivity", "Mouse sensitivity" } };
        if (year != 2011)
            for (Option &o : list) if (auto it = kEn.find(o.key); it != kEn.end()) o.en = it->second;
    }
    return list;
}

const Option *find(int year, const std::string &key)
{
    for (const Option &o : all(year)) if (o.key == key) return &o;
    return nullptr;
}

}  // namespace

const std::vector<Group> &groups(int tab)
{
    static const std::vector<Group> k[5] = {
        { { "TELA", 0 }, { "TAXA DE QUADROS", 1 } },
        { { "QUALIDADE", 0 }, { "DETALHES", 1 } },
        { { "CONTROLE", 0 }, { "TECLADO", 1 } },
        { { "JOGO", 0 }, { "SISTEMA", 1 }, { "CPU", 1 }, { "ONLINE", 1 } },
        { { "SAÍDA", 0 } },
    };
    static const std::vector<Group> none;
    return tab >= 0 && tab < 5 ? k[tab] : none;
}

std::vector<Option> options(int year, int tab)
{
    if (year < 2007 || year > 2011) return {};
    std::vector<Option> out;
    for (const Option &o : all(year))
        if (o.tab == tab) out.push_back(o);
    return out;
}

void load(int year, const std::string &toml, const std::string &backend)
{
    State &s = g_state[year];
    s.backend = backend.empty() ? "default" : backend;
    const long long stamp = file_stamp(toml);
    if (s.path == toml && s.stamp == stamp) return;
    s.path = toml;
    s.stamp = stamp;
    s.file.clear();
    toml_read(toml, s.file);
}

// Parte i de um valor "a|b|c" (opcoes gravadas em varias chaves).
std::string part(const std::string &v, size_t i)
{
    size_t at = 0;
    for (size_t k = 0; k < i; ++k) { at = v.find('|', at); if (at == std::string::npos) return {}; ++at; }
    const size_t e = v.find('|', at);
    return v.substr(at, e == std::string::npos ? std::string::npos : e - at);
}

// O valor gravado no arquivo (sem as alteracoes pendentes); chaves ausentes ficam com o padrao do port.
std::string stored(const State &s, const Option &o)
{
    if (o.key == "@backend") return s.backend;
    if (o.extra.empty()) { auto it = s.file.find(o.key); return it != s.file.end() ? it->second : o.def; }
    std::string out;
    for (size_t i = 0; i <= o.extra.size(); ++i) {
        const std::string &k = i ? o.extra[i - 1] : o.key;
        auto it = s.file.find(k);
        if (i) out += '|';
        out += it != s.file.end() ? it->second : part(o.def, i);
    }
    return out;
}

std::string value(int year, const Option &o)
{
    const State &s = g_state[year];
    if (auto it = s.pending.find(o.key); it != s.pending.end()) return it->second;
    return stored(s, o);
}

int index(int year, const Option &o)
{
    std::string v = value(year, o);
    for (size_t i = 0; i < o.values.size(); ++i) if (o.values[i] == v) return (int)i;
    // aspas opcionais e maiusculas (o launcher do 2011 compara sem diferenciar)
    auto norm = [](std::string x) {
        x.erase(std::remove(x.begin(), x.end(), '"'), x.end());
        for (char &c : x) c = (char)tolower((unsigned char)c);
        return x;
    };
    for (size_t i = 0; i < o.values.size(); ++i) if (norm(o.values[i]) == norm(v)) return (int)i;
    if (o.key == "native_max_scale") {   // render_index do launcher do 2011: a linha pelas tres chaves
        const int maxScale = atoi(part(v, 0).c_str()), height = atoi(part(v, 2).c_str());
        const double res = atof(part(v, 1).c_str());
        int best = 0;
        for (size_t i = 0; i < o.values.size(); ++i) {
            const int mi = atoi(part(o.values[i], 0).c_str()), hi = atoi(part(o.values[i], 2).c_str());
            const double ri = atof(part(o.values[i], 1).c_str());
            const int hb = atoi(part(o.values[(size_t)best], 2).c_str());
            const double rb = atof(part(o.values[(size_t)best], 1).c_str());
            if (height > 0) { if (hi > 0 && (hb == 0 || std::abs(hi - height) < std::abs(hb - height))) best = (int)i; }
            else if (res > 0.0 && res < 0.99) { if (ri < 0.99 && std::fabs(ri - res) < std::fabs(rb - res)) best = (int)i; }
            else if (mi == maxScale && ri >= 0.99 && hi == 0) best = (int)i;
        }
        return best;
    }
    if (o.key == "native_shadows") {   // como o graphics_page.cpp le: desligadas, ou o tamanho do mapa
        if (part(v, 0) == "false") return 0;
        const double size = atof(part(v, 1).c_str());
        return size < 0.375 ? 1 : size < 0.75 ? 2 : 3;
    }
    if (o.key == "mnk_sensitivity") {   // um double gravado pelo SDK ("1.000000"): o valor mais proximo
        const double x = atof(v.c_str());
        int best = 0;
        for (size_t i = 1; i < o.values.size(); ++i)
            if (std::fabs(atof(o.values[i].c_str()) - x) < std::fabs(atof(o.values[(size_t)best].c_str()) - x)) best = (int)i;
        return best;
    }
    if (o.key == "window_width") {   // um tamanho fora da lista: o de altura mais proxima
        const int h = atoi(part(v, 1).c_str());
        int best = 0, bestDiff = 1 << 30;
        for (size_t i = 0; i < o.values.size(); ++i) {
            const int d = std::abs(atoi(part(o.values[i], 1).c_str()) - h);
            if (d < bestDiff) { bestDiff = d; best = (int)i; }
        }
        return best;
    }
    if (!o.extra.empty()) {   // a primeira chave decide (fullscreen, perf_overlay, native_aa, native_upscale desligado)
        for (size_t i = 0; i < o.values.size(); ++i) if (norm(part(o.values[i], 0)) == norm(part(v, 0))) return (int)i;
    }
    if (o.key == "svr_render_scale") {   // ResolutionRow: a altura mais proxima
        const int raw = atoi(v.c_str());
        const int height = raw <= 0 ? 0 : raw <= 8 ? 720 * raw : raw;
        int best = 0, bestDiff = 1 << 30;
        for (size_t i = 1; height && i < o.values.size(); ++i) {
            const int x = atoi(o.values[i].c_str()), h = x <= 8 ? 720 * x : x;
            if (std::abs(h - height) < bestDiff) { bestDiff = std::abs(h - height); best = (int)i; }
        }
        return best;
    }
    if (o.key == "bd_aspect_ratio") return 0;   // 0 (16:9) e 1 (4:3) desenham 16:9
    for (size_t i = 0; i < o.values.size(); ++i) if (o.values[i] == o.def) return (int)i;
    return 0;
}

void set(int year, const Option &o, int choice)
{
    if (choice < 0 || choice >= (int)o.values.size()) return;
    State &s = g_state[year];
    const std::string &v = o.values[(size_t)choice];
    const std::string saved = stored(s, o);
    if (v == saved) s.pending.erase(o.key); else s.pending[o.key] = v;
}

bool dirty(int year) { auto it = g_state.find(year); return it != g_state.end() && !it->second.pending.empty(); }
bool any_dirty() { for (auto &[y, s] : g_state) if (!s.pending.empty()) return true; return false; }
void discard(int year) { g_state[year].pending.clear(); }

bool save(int year, std::string &error, std::string &backendOut)
{
    State &s = g_state[year];
    backendOut.clear();
    std::map<std::string, std::string> changes;
    for (auto &[k, v] : s.pending) {
        if (k == "@backend") { backendOut = v; continue; }
        const Option *o = find(year, k);
        if (!o || o->extra.empty()) { changes[k] = v; continue; }
        for (size_t i = 0; i <= o->extra.size(); ++i) changes[i ? o->extra[i - 1] : k] = part(v, i);
    }
    if (!changes.empty()) {
        if (s.path.empty()) { error = "Pasta do port não encontrada."; return false; }
        if (!toml_write(s.path, changes, error)) return false;
        for (auto &[k, v] : changes) s.file[k] = v;
        s.stamp = file_stamp(s.path);
    }
    if (!backendOut.empty()) s.backend = backendOut;
    s.pending.clear();
    return true;
}

std::string summary(int year)
{
    auto pick = [&](const char *key) -> std::string {
        const Option *o = find(year, key);
        if (!o) return {};
        std::string t = tr(o->choices[(size_t)index(year, *o)]);
        const auto paren = t.find(" (");
        return paren == std::string::npos ? t : t.substr(0, paren);
    };
    std::vector<std::string> parts;
    if (year == 2011) parts = { pick("fullscreen"), pick("native_max_scale") == std::string(tr("Automática")) ? std::string(tr("Resolução automática"))
                                                                                           : pick("native_max_scale"),
                                pick("frame_rate"), pick("gpu_backend") == std::string(tr("Automática")) ? std::string(tr("API automática")) : pick("gpu_backend") };
    else parts = { pick("svr_render_scale") == std::string(tr("Automática")) ? std::string(tr("Resolução automática")) : pick("svr_render_scale"),
                   pick("svr_60fps"), pick("bd_aspect_ratio"), pick("@backend") == std::string(tr("Automática")) ? std::string(tr("API automática")) : pick("@backend") };
    std::string out;
    for (const std::string &p : parts) { if (p.empty()) continue; if (!out.empty()) out += "   |   "; out += p; }
    return out;
}

const std::vector<KeyBind> &keybinds()
{
    // A ordem e os padroes de REXCVAR_DEFINE_STRING(keybind_*) no mnk_input_driver.cpp (iguais nos SDKs 2008-2010).
    static const std::vector<KeyBind> k = {
        { "keybind_a", "A button", "Botão A", "Semicolon,Space" },
        { "keybind_b", "B button", "Botão B", "Quote,Backspace" },
        { "keybind_x", "X button", "Botão X", "L" },
        { "keybind_y", "Y button", "Botão Y", "P" },
        { "keybind_left_trigger", "Left trigger", "Gatilho esquerdo", "Q,I" },
        { "keybind_right_trigger", "Right trigger", "Gatilho direito", "E,O" },
        { "keybind_left_shoulder", "Left shoulder", "Botão de ombro esquerdo", "1" },
        { "keybind_right_shoulder", "Right shoulder", "Botão de ombro direito", "3" },
        { "keybind_lstick_up", "Left stick up", "Analógico esquerdo para cima", "W" },
        { "keybind_lstick_down", "Left stick down", "Analógico esquerdo para baixo", "S" },
        { "keybind_lstick_left", "Left stick left", "Analógico esquerdo para a esquerda", "A" },
        { "keybind_lstick_right", "Left stick right", "Analógico esquerdo para a direita", "D" },
        { "keybind_lstick_press", "Left stick press", "Pressionar analógico esquerdo", "F" },
        { "keybind_rstick_up", "Right stick up", "Analógico direito para cima", "Up" },
        { "keybind_rstick_down", "Right stick down", "Analógico direito para baixo", "Down" },
        { "keybind_rstick_left", "Right stick left", "Analógico direito para a esquerda", "Left" },
        { "keybind_rstick_right", "Right stick right", "Analógico direito para a direita", "Right" },
        { "keybind_rstick_press", "Right stick press", "Pressionar analógico direito", "K" },
        { "keybind_dpad_up", "D-pad up", "Direcional para cima", "Shift+Up" },
        { "keybind_dpad_down", "D-pad down", "Direcional para baixo", "Shift+Down" },
        { "keybind_dpad_left", "D-pad left", "Direcional para a esquerda", "Shift+Left" },
        { "keybind_dpad_right", "D-pad right", "Direcional para a direita", "Shift+Right" },
        { "keybind_back", "Back button", "Botão Back", "Z,Tab" },
        { "keybind_start", "Start button", "Botão Start", "X,Return" },
    };
    return k;
}

static std::string unquote(std::string v)
{
    if (v.size() >= 2 && v.front() == '"' && v.back() == '"') v = v.substr(1, v.size() - 2);
    return v;
}

std::string key_value(int year, const KeyBind &k)
{
    const State &s = g_state[year];
    if (auto it = s.pending.find(k.key); it != s.pending.end()) return unquote(it->second);
    if (auto it = s.file.find(k.key); it != s.file.end()) return unquote(it->second);
    return k.def;
}

void key_set(int year, const KeyBind &k, const std::string &value)
{
    State &s = g_state[year];
    auto it = s.file.find(k.key);
    const std::string saved = it != s.file.end() ? unquote(it->second) : std::string(k.def);
    if (value == saved) s.pending.erase(k.key); else s.pending[k.key] = "\"" + value + "\"";
}

bool keys_pending(int year)
{
    auto it = g_state.find(year);
    if (it == g_state.end()) return false;
    for (auto &[k, v] : it->second.pending) if (k.rfind("keybind_", 0) == 0) return true;
    return false;
}

std::string tip(const Option &o)
{
    if (o.en.empty()) return o.tip;
    return "Original: \"" + o.en + "\"\n" + o.tip;
}

bool toml_read(const std::string &path, std::map<std::string, std::string> &out)
{
    std::string text;
    if (!read_file(path, text, 1u << 20)) return false;
    if (text.size() >= 3 && (unsigned char)text[0] == 0xEF) text = text.substr(3);
    for (const std::string &line : split_lines(text)) {
        const std::string t = trim(line);
        if (!t.empty() && t[0] == '[') break;   // so o topo do arquivo, como o launcher do 2011
        std::string k, v;
        if (toml_kv(t, k, v)) out[k] = v;
    }
    return true;
}

// toml_set do launcher do SvR 2011 (MIT), para varias chaves: troca a linha da chave no topo do arquivo ou insere antes
// da primeira secao (sem linhas vazias no fim); o resto do arquivo, comentarios incluidos, fica como estava.
bool toml_write(const std::string &path, const std::map<std::string, std::string> &changes, std::string &error)
{
    std::string text;
    std::vector<std::string> lines;
    if (read_file(path, text, 1u << 20)) lines = split_lines(text);
    for (const auto &[key, value] : changes) {
        const std::string line = key + " = " + value;
        bool done = false;
        int insertAt = -1;
        for (size_t i = 0; i < lines.size(); ++i) {
            const std::string t = trim(lines[i]);
            if (!t.empty() && t[0] == '[') { insertAt = (int)i; break; }
            std::string k, v;
            if (toml_kv(t, k, v) && k == key) {
                if (!done) { lines[i] = line; done = true; }
                else { lines.erase(lines.begin() + (long)i); --i; }
            }
        }
        if (!done) {
            if (insertAt < 0) insertAt = (int)lines.size();
            while (insertAt > 0 && trim(lines[(size_t)insertAt - 1]).empty()) --insertAt;
            lines.insert(lines.begin() + insertAt, line);
        }
    }
    std::string out;
    for (const std::string &l : lines) out += l + "\n";
    if (!write_file(path, out)) { error = "Não foi possível gravar " + path + "."; return false; }
    return true;
}

}  // namespace wwe
