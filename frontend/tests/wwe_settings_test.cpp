// WWE SmackDown vs. Raw Collection - teste do catalogo wwe_settings com fixture sintetica (sem jogo, sem ISO).
// Compila wwe_settings.cpp com versoes minimas de widen/read_file/write_file (as de util.cpp puxam o resto do launcher).
// Uso: wwe_settings_test.exe <pasta temporaria>. Codigo de saida 0 = todos os casos passaram.
#include "../src/wwe_settings.h"
#include <cstdio>
#include <deque>
#include <fstream>
#include <sstream>
#include <windows.h>

std::wstring widen(const std::string &s)
{
    std::wstring w(s.size() + 1, L'\0');
    w.resize((size_t)MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, w.data(), (int)w.size()) - 1);
    return w;
}
bool read_file(const std::string &path, std::string &out, size_t)
{
    std::ifstream f(widen(path), std::ios::binary);
    if (!f) return false;
    std::stringstream ss; ss << f.rdbuf(); out = ss.str();
    return true;
}
bool write_file(const std::string &path, const std::string &data)
{
    std::ofstream f(widen(path), std::ios::binary | std::ios::trunc);
    f << data;
    return (bool)f;
}

static int g_fail = 0;
static void check(bool ok, const char *what)
{
    std::printf("%s  %s\n", ok ? "OK  " : "FALHA", what);
    if (!ok) g_fail++;
}
static const wwe::Option *opt(int year, const std::string &key)
{
    static std::deque<wwe::Option> keep;
    for (int t = 0; t < 5; t++)
        for (const auto &o : wwe::options(year, t)) if (o.key == key) { keep.push_back(o); return &keep.back(); }
    return nullptr;
}
static std::string choice(int year, const char *key) { const auto *o = opt(year, key); return o ? o->choices[(size_t)wwe::index(year, *o)] : "?"; }

int main(int argc, char **argv)
{
    const std::string dir = argc > 1 ? argv[1] : ".";
    const std::string toml = dir + "\\svr2011.toml";
    write_file(toml, "# fixture\nfullscreen = true\nfullscreen_exclusive = true\nnative_max_scale = 2\n"
                     "native_render_scale = 1.0000\nnative_scene_height = 1080\nnative_upscale = \"fsr1\"\n"
                     "native_upscale_quality = 2\nnative_aa = 3\ngpu_backend = \"VULKAN\"\nmatch_camera = 2\n"
                     "online_xuid = \"0\"\n\n[mods]\nfullscreen = false\n");
    int count = 0;
    for (int t = 0; t < 5; t++) count += (int)wwe::options(2011, t).size();
    check(count == 42, "2011: 42 opcoes nas cinco abas (launcher nativo e paginas do jogo)");
    for (int t = 0; t < 5; t++) for (const auto &o : wwe::options(2011, t)) {
        bool ok = !o.en.empty() && o.choices.size() == o.values.size() && !o.tip.empty();
        if (!ok) std::printf("      opcao incompleta: %s\n", o.key.c_str());
        if (!ok) g_fail++;
    }
    wwe::load(2011, toml, "");
    check(choice(2011, "fullscreen") == "Tela cheia (exclusiva)", "le o modo pelas duas chaves");
    check(choice(2011, "native_max_scale") == "1080p", "le a resolucao de renderizacao pelas tres chaves");
    check(choice(2011, "native_upscale") == "FSR 1 Equilibrado", "le o escalonamento e a qualidade");
    check(choice(2011, "native_aa") == "3x (9 amostras)", "le o antisserrilhamento");
    check(choice(2011, "gpu_backend") == "Vulkan", "le a API sem diferenciar maiusculas");
    check(choice(2011, "match_camera") == "Próxima", "le a camera");
    check(choice(2011, "unlock_everything") == "Ligado", "chave ausente usa o padrao do launcher (tudo desbloqueado)");
    check(choice(2011, "perf_overlay") == "FPS (F2)", "sobreposicao ausente usa o padrao do launcher");
    check(wwe::tip(*opt(2011, "skip_training")).find("Skip practice ring") != std::string::npos, "dica traz o nome original");
    check(wwe::tip(*opt(2008, "svr_edge_blur")).find("Edge blur") != std::string::npos, "dica do 2008 traz o nome original");

    wwe::set(2011, *opt(2011, "fullscreen"), 0);          // Janela
    wwe::set(2011, *opt(2011, "native_max_scale"), 2);    // 480p
    wwe::set(2011, *opt(2011, "native_aa"), 0);           // desligado
    wwe::set(2011, *opt(2011, "skip_training"), 0);       // ligado
    check(wwe::dirty(2011), "alteracoes pendentes");
    std::string err, backend;
    check(wwe::save(2011, err, backend) && backend.empty(), "SALVAR grava sem erro");
    std::string text;
    read_file(toml, text, 1 << 20);
    auto has = [&](const char *line) { return text.find(std::string(line) + "\n") != std::string::npos; };
    check(has("fullscreen = false") && has("fullscreen_exclusive = false"), "grava o modo nas duas chaves");
    check(has("native_max_scale = 1") && has("native_render_scale = 0.6667") && has("native_scene_height = 0"),
          "grava a resolucao nas tres chaves, como o launcher nativo");
    check(has("native_aa = 1") && has("native_2x_msaa = false"), "grava o antisserrilhamento nas duas chaves");
    check(has("skip_training = true"), "grava a opcao nova");
    check(has("native_upscale = \"fsr1\"") && has("online_xuid = \"0\"") && has("# fixture"), "preserva o resto do topo");
    check(text.find("[mods]\nfullscreen = false\n") != std::string::npos, "preserva a secao [mods]");
    check(text.find("skip_training = true\n\n[mods]") != std::string::npos || text.find("skip_training = true\n[mods]") != std::string::npos,
          "insere a chave nova antes da primeira secao");
    wwe::load(2011, toml, "");
    check(choice(2011, "native_max_scale") == "480p" && choice(2011, "fullscreen") == "Janela", "rele o que gravou");
    // 2008: as teclas do F4
    const std::string t08 = dir + "\\svr2008.toml";
    write_file(t08, "fullscreen = true\nkeybind_x = \"M\"\n");
    wwe::load(2008, t08, "");
    check(wwe::keybinds().size() == 24, "2008: 24 teclas do F4");
    check(wwe::key_value(2008, wwe::keybinds()[2]) == "M", "le a tecla gravada sem aspas");
    check(wwe::key_value(2008, wwe::keybinds()[0]) == "Semicolon,Space", "tecla ausente usa o padrao do SDK");
    wwe::key_set(2008, wwe::keybinds()[0], "Space");
    wwe::key_set(2008, wwe::keybinds()[3], "P");   // igual ao padrao: nada a gravar
    check(wwe::keys_pending(2008), "tecla pendente");
    check(wwe::save(2008, err, backend), "SALVAR grava as teclas");
    read_file(t08, text, 1 << 20);
    check(text.find("keybind_a = \"Space\"\n") != std::string::npos && text.find("keybind_y") == std::string::npos &&
          text.find("keybind_x = \"M\"\n") != std::string::npos, "grava como o SaveConfig do SDK, so o que mudou");
    std::printf(g_fail ? "%d falha(s)\n" : "todos os casos passaram\n", g_fail);
    return g_fail ? 1 : 0;
}
