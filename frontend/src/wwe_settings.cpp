// WWE SmackDown vs. Raw Collection - catalogo das opcoes reais dos ports (ver wwe_settings.h)
#include "wwe_settings.h"
#include "util.h"
#include <algorithm>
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

// 2008-2010: as linhas de settings_menu.h (Rows / Apply), na mesma ordem e com os mesmos valores.
std::vector<Option> legacy(int year)
{
    std::vector<Option> v;
    // EXIBICAO
    v.push_back(row("fullscreen", "Modo de exibição", 0, 0, { "Tela cheia", "Janela" }, { "true", "false" }, "true",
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
    v.push_back(row("svr_render_scale", "Resolução interna", 1, 0,
                    { "Automática (recomendada)", "480p (PCs modestos)", "720p (original)", "1080p", "1440p", "4K", "8K" },
                    { "0", "480", "1", "1080", "2", "3", "6" }, "0",
                    "O jogo renderiza nesta resolução e escala para a tela. Vale na próxima vez que o jogo abrir."));
    v.push_back(row("svr_edge_blur", "Desfoque de bordas", 1, 1, kOnOff, { "false", "true" }, "false",
                    "O antisserrilhamento do próprio jogo desfoca as bordas. Desligado mantém a imagem nítida.", 1));
    v.push_back(row("svr_depth_of_field", "Desfoque de fundo", 1, 1, kOnOff, { "false", "true" }, "false",
                    "Profundidade de campo: o jogo desfoca a plateia e a arena atrás dos lutadores.", 1));
    // CONTROLES
    v.push_back(row("svr_controllers_shared", "Controles", 2, 0, { "Jogadores separados", "Todos no jogador 1" },
                    { "false", "true" }, year == 2009 ? "true" : "false",
                    "Jogadores separados: cada controle é um jogador. Todos no jogador 1: qualquer controle comanda o jogador 1."));
    v.push_back(row("mnk_mode", "Teclado como controle", 2, 1, { "Ligado", "Desligado" }, { "true", "false" }, "true",
                    "O teclado funciona como um controle (redefina as teclas com F4 no jogo). Ainda não testado pelo port.", 0));
    // JOGABILIDADE
    if (year == 2008)
        v.push_back(row("user_language", "Idioma do jogo", 3, 0, { "English", "Español", "Deutsch", "Italiano" },
                        { "1", "5", "3", "6" }, "1", "O idioma dos textos e menus (a narração continua em inglês). Muda quando o jogo reinicia."));
    else
        v.push_back(row("user_language", "Idioma do jogo", 3, 0, { "English", "Español", "Français", "Deutsch", "Italiano" },
                        { "1", "5", "4", "3", "6" }, "1", "O idioma dos textos e menus (a narração continua em inglês). Muda quando o jogo reinicia."));
    v.push_back(row("svr_unlock_all", "Desbloquear tudo", 3, 0, { "Desligado", "Ligado" }, { "false", "true" }, "false",
                    "Libera lutadores, arenas e itens. Recompensas ganhas enquanto estiver ligado não são salvas.", 1));
    v.push_back(row("svr_high_priority", "Prioridade da CPU", 3, 1, { "Normal", "Alta (PCs ocupados ou modestos)" },
                    { "false", "true" }, "false", "Alta dá preferência ao jogo quando outros programas disputam o processador."));
    v.push_back(row("svr_check_updates", "Procurar atualizações do port", 3, 1, { "Ao abrir o jogo", "Desligado" },
                    { "true", "false" }, "true", "Ao abrir, o port consulta se há uma versão nova. Nada é baixado sem confirmação."));
    // AUDIO
    v.push_back(row("audio_mute", "Som do jogo", 4, 0, { "Ligado", "Mudo" }, { "false", "true" }, "false",
                    "Silencia todo o som do jogo."));
    return v;
}

// 2011: as chaves que a aba Settings do launcher nativo grava (settings_load / settings_save) e que nao dependem de
// outras chaves combinadas (a resolucao, por exemplo, ocupa tres chaves e fica no launcher nativo).
std::vector<Option> svr2011()
{
    std::vector<Option> v;
    v.push_back(row("fullscreen", "Modo de exibição", 0, 0, { "Janela", "Tela cheia" }, { "false", "true" }, "false",
                    "Janela ou tela cheia."));
    v.push_back(row("vsync", "Sincronização vertical", 0, 1, { "Ligada", "Desligada" }, { "true", "false" }, "true",
                    "Sincroniza os quadros com o monitor.", 0));
    v.push_back(row("input_backend", "API do controle", 2, 0, { "XInput (padrão)", "SDL" }, { "\"xinput\"", "\"sdl\"" },
                    "\"xinput\"", "XInput atende controles Xbox. SDL atende outros controles."));
    v.push_back(row("audio_mute", "Som do jogo", 4, 0, { "Ligado", "Mudo" }, { "false", "true" }, "false",
                    "Silencia todo o som do jogo."));
    v.push_back(row("audio_backend", "Saída de áudio", 4, 0, { "XAudio2 (padrão)", "SDL" }, { "\"xaudio2\"", "\"sdl\"" },
                    "\"xaudio2\"", "XAudio2 usa 5.1 em sistemas surround e estéreo nos demais. SDL é a alternativa."));
    return v;
}

const std::vector<Option> &all(int year)
{
    static std::map<int, std::vector<Option>> cache;
    auto &list = cache[year];
    if (list.empty()) list = year == 2011 ? svr2011() : legacy(year);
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
        { { "JOGO", 0 }, { "SISTEMA", 1 } },
        { { "SAÍDA", 0 } },
    };
    static const std::vector<Group> none;
    return tab >= 0 && tab < 5 ? k[tab] : none;
}

std::vector<Option> options(int year, int tab)
{
    if (year < 2008 || year > 2011) return {};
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

std::string value(int year, const Option &o)
{
    const State &s = g_state[year];
    if (auto it = s.pending.find(o.key); it != s.pending.end()) return it->second;
    if (o.key == "@backend") return s.backend;
    if (auto it = s.file.find(o.key); it != s.file.end()) return it->second;
    return o.def;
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
    std::string saved = o.key == "@backend" ? s.backend : (s.file.count(o.key) ? s.file[o.key] : o.def);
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
        if (k == "@backend") backendOut = v; else changes[k] = v;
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
        std::string t = o->choices[(size_t)index(year, *o)];
        const auto paren = t.find(" (");
        return paren == std::string::npos ? t : t.substr(0, paren);
    };
    std::vector<std::string> parts;
    if (year == 2011) parts = { pick("fullscreen"), "VSync " + pick("vsync"), pick("input_backend"), pick("audio_backend") };
    else parts = { pick("svr_render_scale") == "Automática" ? "Resolução automática" : pick("svr_render_scale"),
                   pick("svr_60fps"), pick("bd_aspect_ratio"), pick("@backend") == "Automática" ? "API automática" : pick("@backend") };
    std::string out;
    for (const std::string &p : parts) { if (p.empty()) continue; if (!out.empty()) out += "   |   "; out += p; }
    return out;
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
