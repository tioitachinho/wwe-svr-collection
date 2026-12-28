#include "cogbox/util.h"
#include "archive.h"
#include "collection_media.h"
#include "session.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cwctype>
#include <filesystem>
#include <fstream>
#include <future>
#include <memory>
#include <regex>
#include <sstream>
#include <shellapi.h>
#include <Xinput.h>
#include <string>
#include <system_error>

namespace fs = std::filesystem;

namespace {
struct Game {
    int year;
    const char* key;
    const wchar_t* exe;
    const wchar_t* vulkan;
};

constexpr std::array<Game, 4> games{{
    {2008, "2008", L"svr2008.exe", L"svr2008_vulkan.exe"},
    {2009, "2009", L"svr2009.exe", L"svr2009_vulkan.exe"},
    {2010, "2010", L"svr2010.exe", L"svr2010_vulkan.exe"},
    {2011, "2011", L"svr2011.exe", nullptr},
}};
constexpr wchar_t installer_name[] = L"SvR2011 Launcher.exe";

fs::path root() { return fs::path(exe_dir_w()); }
fs::path bundled_port(const Game& g) { return root() / L"ports" / g.key; }
bool regular(const fs::path& path)
{
    std::error_code error;
    return fs::is_regular_file(path, error);
}
bool directory(const fs::path& path)
{
    std::error_code error;
    return fs::is_directory(path, error);
}
std::string utf8(const fs::path& path) { return narrow(path.wstring()); }
fs::path from_utf8(const std::string& text) { return fs::path(widen(text)); }

fs::path installed_port(const Ini& settings, const Game& g)
{
    const auto configured = settings.get(g.key, "PortFolder");
    if (!configured.empty()) return from_utf8(configured);
    const auto media = from_utf8(settings.get(g.key, "Media"));
    if (g.year == 2011 && directory(media) && regular(media / g.exe)) return media;
    return bundled_port(g);
}

bool is_image(const fs::path& path)
{
    auto extension = path.extension().wstring();
    std::transform(extension.begin(), extension.end(), extension.begin(), [](wchar_t ch) {
        return static_cast<wchar_t>(std::towlower(ch));
    });
    return extension == L".iso" || extension == L".xiso";
}

fs::path discover_media(const fs::path& base, const Game& g)
{
    if (g.year == 2011) return regular(base / L"default.xex") ? base : fs::path{};
    for (const auto& folder : {base / L"assets", base}) {
        if (regular(folder / L"default.xex") && collection_media::Inspect(folder, g.year)) return folder;
    }

    std::error_code error;
    fs::path image;
    bool multiple = false;
    for (fs::directory_iterator entry(base, error), end; !error && entry != end; entry.increment(error)) {
        const auto& candidate = entry->path();
        if (!is_image(candidate) || !regular(candidate) || !collection_media::Inspect(candidate, g.year)) continue;
        if (!image.empty()) {
            multiple = true;
            break;
        }
        image = candidate;
    }
    if (!multiple && !image.empty()) return image;

    std::string remembered;
    if (!read_file(utf8(base / (std::string("svr") + g.key + "-game.txt")), remembered, 32768)) return {};
    const auto newline = remembered.find_first_of("\r\n");
    if (newline != std::string::npos) remembered.resize(newline);
    const auto last = remembered.find_last_not_of(' ');
    if (last == std::string::npos) return {};
    remembered.resize(last + 1);
    auto path = from_utf8(remembered);
    if (path.is_relative()) path = base / path;
    if ((regular(path / L"default.xex") || (is_image(path) && regular(path))) &&
        collection_media::Inspect(path, g.year)) return path;
    return {};
}

fs::path selected_media(const Ini& settings, const Game& g)
{
    const auto value = settings.get(g.key, "Media");
    if (!value.empty()) return from_utf8(value);
    return discover_media(installed_port(settings, g), g);
}

fs::path play_media(const Ini& settings, const Game& g)
{
    if (g.year == 2011) return discover_media(installed_port(settings, g), g);
    return selected_media(settings, g);
}

std::wstring checked_media(const fs::path& media, const Game& g)
{
    if (media.empty()) return L"Selecione uma ISO ou uma pasta instalada.";
    const auto result = collection_media::Inspect(media, g.year);
    if (!result) return L"Mídia recusada. " + widen(result.error);
    return {};
}

template<class Update>
bool update_config(Ini& settings, Update update)
{
    const auto lock_path = widen(settings.path) + L".lock";
    const auto close = [](void* handle) { if (handle != INVALID_HANDLE_VALUE) CloseHandle(handle); };
    const std::unique_ptr<void, decltype(close)> lock(
        CreateFileW(lock_path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                    nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr), close);
    if (lock.get() == INVALID_HANDLE_VALUE) return false;
    OVERLAPPED offset{};
    if (!LockFileEx(lock.get(), LOCKFILE_EXCLUSIVE_LOCK, 0, 1, 0, &offset)) return false;
    Ini next;
    if (!next.load(settings.path) && regular(from_utf8(settings.path))) return false;
    update(next);
    if (!next.save()) return false;
    settings = std::move(next);
    return true;
}

bool remember_media(Ini& settings, const Game& g, const fs::path& media, bool select = false)
{
    return update_config(settings, [&](Ini& next) {
        next.set(g.key, "Media", utf8(media));
        if (select) next.seti("Launcher", "Title", g.year);
    });
}

bool remember_backend(Ini& settings, const Game& g, const std::string& backend)
{
    return update_config(settings, [&](Ini& next) { next.set(g.key, "Backend", backend); });
}

std::wstring remember_port(Ini& settings, const Game& g, const fs::path& folder)
{
    std::error_code fs_error;
    const auto path = fs::canonical(folder, fs_error);
    if (fs_error || !regular(path / g.exe)) {
        return L"Selecione a pasta que contém " + std::wstring(g.exe) + L".";
    }
    for (const auto& other : games) {
        if (other.year != g.year && regular(path / other.exe)) {
            return L"Selecione um diretório independente para preservar as DLLs deste título.";
        }
    }
    if (!update_config(settings, [&](Ini& next) { next.set(g.key, "PortFolder", utf8(path)); }))
        return L"Falha ao gravar Collection.ini.";
    return {};
}

fs::path title_logs(const Game& g) { return root() / L"logs" / g.key; }

// Collection profile layout follows COGBox profiles.cpp. Xbox saves remain title-local.
bool valid_profile(const std::string& name)
{
    return !name.empty() && name.size() <= 48 && _stricmp(name.c_str(), "default") != 0 &&
           name.find_first_not_of("0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ-_") == std::string::npos;
}

std::string active_profile(const Ini& settings)
{
    const auto name = settings.get("Launcher", "Profile");
    return valid_profile(name) ? name : "";
}

fs::path profile_title(const std::string& profile, const Game& game)
{
    return root() / L"profiles" / (profile + "-player") / game.key;
}

bool select_profile(Ini& settings, const std::string& name)
{
    if (!name.empty() && !valid_profile(name)) return false;
    if (!name.empty()) {
        // Windows folder names ignore case: "TioItachinho" typed over an existing "tioitachinho" is the same profile
        // written another way. Its folder takes the typed spelling and keeps the saves (the .ini sections ignore case).
        const auto folder = profile_title(name, games.front()).parent_path();
        std::error_code error;
        for (fs::directory_iterator entry(folder.parent_path(), error), end; !error && entry != end; entry.increment(error)) {
            const auto found = entry->path().filename().wstring(), wanted = folder.filename().wstring();
            if (found == wanted || _wcsicmp(found.c_str(), wanted.c_str()) != 0) continue;
            if (!MoveFileExW(entry->path().c_str(), folder.c_str(), 0)) return false;
            break;
        }
        fs::create_directories(folder);
    }
    return update_config(settings, [&](Ini& next) { next.set("Launcher", "Profile", name); });
}

fs::path settings_file(const Game& g, const fs::path& base)
{
    return base / (std::string("svr") + g.key + ".toml");
}

constexpr const char* shared_bindings[] = {
    "keybind_a", "keybind_b", "keybind_x", "keybind_y", "keybind_start", "keybind_back",
    "keybind_left_shoulder", "keybind_right_shoulder", "keybind_left_trigger", "keybind_right_trigger",
    "keybind_lstick_up", "keybind_lstick_down", "keybind_lstick_left", "keybind_lstick_right", "keybind_lstick_press",
    "keybind_rstick_up", "keybind_rstick_down", "keybind_rstick_left", "keybind_rstick_right", "keybind_rstick_press",
    "keybind_dpad_up", "keybind_dpad_down", "keybind_dpad_left", "keybind_dpad_right",
};

std::string controls_section(const Ini& settings)
{
    return "Controls-" + active_profile(settings);
}

bool capture_controls(Ini& settings, const Game& source)
{
    std::string data;
    if (!read_file(utf8(settings_file(source, installed_port(settings, source))), data, 1 << 20)) return false;
    if (data.compare(0, 3, "\xEF\xBB\xBF") == 0) data.erase(0, 3);
    const std::regex assignment(R"bind(^\s*(keybind_[a-z_]+)\s*=\s*"([A-Za-z0-9+, ]+)"\s*(#.*)?$)bind");
    std::map<std::string, std::string> bindings;
    for (std::istringstream lines(data); std::getline(lines, data);) {
        const auto first = data.find_first_not_of(" \t");
        if (first != std::string::npos && data[first] == '[') break;
        std::smatch match;
        if (!std::regex_match(data, match, assignment)) continue;
        const auto key = match[1].str();
        const auto value = match[2].str();
        if (std::find(std::begin(shared_bindings), std::end(shared_bindings), key) == std::end(shared_bindings)) continue;
        auto lower = value;
        std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c) { return char(std::tolower(c)); });
        if (lower.find("mouse") != std::string::npos || lower.find("wheel") != std::string::npos) continue;
        if (!bindings.emplace(key, value).second) return false;
    }
    if (bindings.empty()) return false;
    return update_config(settings, [&](Ini& next) {
        const auto section = controls_section(next);
        next.clear_section(section);
        for (const auto& [key, value] : bindings) next.set(section, key, value);
    });
}

bool valid_pad_layout(const std::string& layout)
{
    if (layout.empty()) return true;
    const std::regex mapping(R"(^([a-z0-9]+)=([a-z0-9]+)$)");
    const std::string buttons = "|a|b|x|y|lb|rb|lt|rt|l3|r3|up|down|left|right|start|back|";
    std::map<std::string, std::string> assignments;
    std::map<std::string, bool> targets;
    std::istringstream pairs(layout);
    for (std::string pair; std::getline(pairs, pair, ',');) {
        std::smatch match;
        if (!std::regex_match(pair, match, mapping)) return false;
        const auto from = match[1].str();
        const auto to = match[2].str();
        if (buttons.find("|" + from + "|") == std::string::npos ||
            buttons.find("|" + to + "|") == std::string::npos ||
            !assignments.emplace(from, to).second || !targets.emplace(to, true).second) return false;
    }
    return layout.back() != ',' && std::all_of(targets.begin(), targets.end(), [&](const auto& entry) {
        return assignments.count(entry.first) != 0;
    });
}

bool capture_pad_layouts(Ini& settings, const Game& g)
{
    if (g.year != 2011) return false;
    std::string data;
    if (!read_file(utf8(settings_file(g, installed_port(settings, g))), data, 1 << 20)) return false;
    if (data.compare(0, 3, "\xEF\xBB\xBF") == 0) data.erase(0, 3);
    const std::regex assignment(R"pad(^\s*(pad_map_p[1-4])\s*=\s*"([a-z0-9,=]*)"\s*(#.*)?$)pad");
    std::map<std::string, std::string> layouts;
    for (std::istringstream lines(data); std::getline(lines, data);) {
        const auto first = data.find_first_not_of(" \t");
        if (first != std::string::npos && data[first] == '[') break;
        if (first == std::string::npos || data.compare(first, 9, "pad_map_p") != 0) continue;
        std::smatch match;
        if (!std::regex_match(data, match, assignment) || !valid_pad_layout(match[2]) ||
            !layouts.emplace(match[1], match[2]).second) return false;
    }
    if (layouts.empty()) return false;
    return update_config(settings, [&](Ini& next) {
        const auto section = "Pad2011-" + active_profile(next);
        next.clear_section(section);
        for (const auto& [key, value] : layouts) next.set(section, key, value);
    });
}

std::string session_stamp();

std::wstring import_saves(const Game& g, const std::string& profile, const fs::path& source)
{
    const auto target = profile_title(profile, g);
    if (!directory(source)) return restore_saves(g.year, source, target);
    const auto temporary = root() / L"backups" / g.key / (session_stamp() + "-import.zip");
    const auto zipped = backup_saves(g.year, source, temporary);
    if (!zipped.empty()) return zipped;
    const auto clean = [](const fs::path* path) { std::error_code error; fs::remove(*path, error); };
    std::unique_ptr<const fs::path, decltype(clean)> cleanup(&temporary, clean);
    return restore_saves(g.year, temporary, target);
}

std::string session_stamp()
{
    return now_stamp() + "-" + std::to_string(GetCurrentProcessId()) + "-" + std::to_string(GetTickCount64());
}

fs::path log_dir(const Game& g) { return title_logs(g) / session_stamp(); }

fs::path archive_path(const Game& g, bool backup)
{
    return root() / (backup ? L"backups" : L"reports") / g.key / (session_stamp() + ".zip");
}

fs::path dlc_inbox(const Game& g, const fs::path& port)
{
    return port / (g.year == 2011 ? L"DLC" : L"dlc");
}

std::wstring import_dlc(const Game& g, const fs::path& port, const fs::path& source)
{
    // STFS marketplace type and title, as checked by the three native importers.
    const auto title = g.year == 2009 ? 0x54510826u : g.year == 2010 ? 0x54510844u : 0x5451085Du;
    std::array<unsigned char, 0x364> header{};
    std::ifstream input(source, std::ios::binary);
    if (!input.read(reinterpret_cast<char*>(header.data()), header.size())) return L"Cabeçalho STFS incompleto.";
    input.close();
    const std::string magic(reinterpret_cast<const char*>(header.data()), 4);
    const auto be32 = [&](size_t offset) {
        return (uint32_t(header[offset]) << 24) | (uint32_t(header[offset + 1]) << 16) |
               (uint32_t(header[offset + 2]) << 8) | uint32_t(header[offset + 3]);
    };
    if ((magic != "LIVE" && magic != "PIRS" && magic != "CON ") || be32(0x344) != 2 || be32(0x360) != title)
        return L"Selecione um pacote STFS de DLC deste título.";
    const auto inbox = dlc_inbox(g, port);
    const auto destination = inbox / source.filename();
    fs::create_directories(inbox);
    const auto staging = inbox / (".import-" + session_stamp());
    if (!fs::create_directory(staging)) return L"Falha ao reservar a pasta de importação.";
    const auto temporary = staging / L"package";
    const bool copied = CopyFileW(source.c_str(), temporary.c_str(), TRUE) != 0;
    const bool published = copied && MoveFileExW(temporary.c_str(), destination.c_str(), MOVEFILE_WRITE_THROUGH);
    if (!published) DeleteFileW(temporary.c_str());
    RemoveDirectoryW(staging.c_str());
    if (published) return {};
    return regular(destination) ? L"Já existe um DLC com esse nome." : L"Falha ao copiar o DLC.";
}

bool launch(Ini& settings, const Game& g, Session& session, std::wstring& error, bool experimental_menu = false,
            bool cogbox_menu = false)
{
    auto executable = installed_port(settings, g) / g.exe;
    if (!regular(executable)) {
        error = L"Instale o port em " + executable.parent_path().wstring() + L".";
        return false;
    }
    const auto media = play_media(settings, g);
    if (g.year == 2011 && !directory(media)) {
        error = L"Instale a ISO do SvR 2011 antes de jogar.";
        return false;
    }
    error = checked_media(media, g);
    if (!error.empty()) return false;
    if (g.year < 2011 && collection_media::IsGamesOnDemand(media)) {
        error = L"Extraia a mídia Games on Demand antes de jogar.";
        return false;
    }

    std::vector<std::wstring> arguments;
    if (g.year != 2011) arguments.push_back(L"--game_data_root=" + media.wstring());
    const auto backend = settings.get(g.key, "Backend");
    if (g.vulkan && (backend == "d3d12" || backend == "vulkan")) {
        if (backend == "vulkan" && !regular(executable.parent_path() / g.vulkan)) {
            error = L"O executável Vulkan deste título está ausente.";
            return false;
        }
        if (cogbox_menu && backend == "vulkan") executable = executable.parent_path() / g.vulkan;
        arguments.push_back(L"--svr_graphics_api=" + widen(backend));
    }
    const auto session_directory = log_dir(g);
    fs::path menu;
    if (experimental_menu) {
        const auto marker = cogbox_menu ? L"collection-menu-v2" : L"collection-menu-v1";
        if ((cogbox_menu ? !g.vulkan : g.year != 2008) || !regular(executable.parent_path() / marker)) {
            error = L"O port com suporte ao menu da coleção não está disponível.";
            return false;
        }
        fs::create_directories(session_directory);
        menu = session_directory / L"menu.txt";
        // Per-session menu declaration and result, adapted from COGBox play.cpp (MIT).
        if (!write_file(utf8(menu), std::string("[menu]\r\nschema=1\r\ngame=") + g.key + "\r\n"
            "[option]\r\nid=Backend\r\nkind=choice\r\nchoices=auto|d3d12|vulkan\r\n")) {
            error = L"Falha ao preparar o menu experimental.";
            return false;
        }
    }
    const auto profile = active_profile(settings);
    fs::path user_data_2011;
    if (!profile.empty()) {
        const auto data = profile_title(profile, g) / (g.year == 2011 ? L"UserData" : L"userdata");
        fs::create_directories(data);
        if (g.year == 2011) user_data_2011 = data;
        else arguments.push_back(L"--user_data_root=" + data.wstring());
    }
    for (const auto* key : shared_bindings) {
        const auto value = settings.get(controls_section(settings), key);
        if (!value.empty() && value.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+, ") ==
            std::string::npos) arguments.push_back(L"--" + widen(key) + L"=" + widen(value));
    }
    if (g.year == 2011) {
        for (const auto& [key, value] : settings.section("Pad2011-" + profile)) {
            if (key.size() == 10 && key.compare(0, 9, "pad_map_p") == 0 &&
                key.back() >= '1' && key.back() <= '4' && valid_pad_layout(value))
                arguments.push_back(L"--" + widen(key) + L"=" + widen(value));
        }
    }
    // 2011: o F12 do port abre a tela "Report a problem", que manda o relatorio ao servidor do autor do port
    // (report_page.cpp, cvar bind_report_problem). Decisao do usuario (01/12/2026): desativada; a interface tem o botao
    // "Relatar um problema do port", que abre a pagina de Issues do GitHub do port.
    if (g.year == 2011) arguments.push_back(L"--bind_report_problem=None");
    // Overlay da Collection (WWECollection.exe, F1 durante o jogo): o menu F1 do proprio port sai do teclado. O atalho e o
    // cvar bind_svr_settings do SDK (svr<ano>_app.h, 2008-2010); "None" nao corresponde a tecla nenhuma (keybinds.cpp).
    // So quando a interface avisa que o overlay esta ativo, para o Collection.exe usado sozinho manter o F1 do port.
    {
        wchar_t overlay[8] = {};
        if (GetEnvironmentVariableW(L"WWE_COLLECTION_OVERLAY", overlay, 8) && overlay[0] == L'1') {
            if (g.year != 2011) arguments.push_back(L"--bind_svr_settings=None");
            else {
                // 2011: o F1 do port e o menu Online (online_overlay.cpp, bind_online_menu); ele passa para o F3, livre
                // no port. A tela cheia exclusiva esconderia o painel por cima: nesta sessao, sem borda (o cvar do SDK
                // fullscreen_exclusive; o TOML do jogador fica como esta).
                arguments.push_back(L"--bind_online_menu=F3");
                arguments.push_back(L"--fullscreen_exclusive=false");
            }
        }
    }
    arguments.push_back(L"--log_file=" + (session_directory / L"game.log").wstring());
    const bool started = session.start(executable, arguments, session_directory, error, user_data_2011, menu);
    if (started) {
        if (!update_config(settings, [&](Ini& next) { next.seti("LastPlayed", g.key, unix_now()); }))
            error = L"Jogo iniciado. Falha ao gravar a data da sessão.";
    }
    return started;
}

bool start_install(const Ini& settings, const Game& g, const fs::path& iso, Session& session, std::wstring& error)
{
    if (!regular(iso) || collection_media::IsGamesOnDemand(iso)) {
        error = L"Selecione um arquivo ISO para instalar.";
        return false;
    }
    const auto target = installed_port(settings, g);
    if (regular(target / L"default.xex")) {
        error = L"Já existe uma instalação nesta pasta. Use as ferramentas do SvR 2011 para repará-la.";
        return false;
    }
    const auto installer = target / installer_name;
    if (!regular(installer) || !regular(target / g.exe)) {
        error = L"Instale o port e o instalador original em " + target.wstring() + L".";
        return false;
    }
    return session.start(installer, {L"--install", iso.wstring(), target.wstring()}, log_dir(g), error);
}

std::wstring extract(const Game& g, const fs::path& iso, const fs::path& destination)
{
    std::string error;
    if (!collection_media::ExtractIso(iso, destination, g.year, error)) return L"Falha na extração. " + widen(error);
    return {};
}

struct Result {
    size_t game;
    fs::path source;
    std::wstring error;
    bool install = false;
    std::wstring success = {};
    std::string profile = {};
};

enum Control {
    Title = 100, Source, PathText, Status, SelectIso, SelectFolder, Extract, Play, Backend,
    PortFolder, Settings, Saves, Dlc, Mods, Logs, Tools, SetPortFolder, SelectGame = 150,
};

struct App {
    HWND window = nullptr;
    std::array<HWND, 160> controls{};
    HFONT heading = nullptr;
    HFONT font = nullptr;
    HBRUSH background = nullptr;
    Ini config;
    Session session;
    std::future<Result> job;
    size_t current = 0;
    bool installing = false;
    bool minimize = false;
    WORD pad_buttons = 0;
    std::wstring message;

    const Game& game() const { return games[current]; }
    bool busy() const { return job.valid() || static_cast<bool>(session); }
};

std::wstring title_of(const Game& g)
{
    return L"SmackDown vs. Raw " + std::to_wstring(g.year);
}

void label(App& app, Control control, const std::wstring& value)
{
    SetWindowTextW(app.controls[control], value.c_str());
}

void refresh(App& app)
{
    const auto& g = app.game();
    const auto media = selected_media(app.config, g);
    const auto base = installed_port(app.config, g);
    const bool installed2011 = g.year == 2011 && regular(base / L"default.xex");
    label(app, Title, title_of(g));
    label(app, PathText, media.empty() ? L"Nenhuma mídia selecionada" : media.wstring());
    const bool god_source = !media.empty() && collection_media::IsGamesOnDemand(media);
    label(app, Extract, god_source ? L"Extrair SVOD" : g.year == 2011 ? L"Instalar ISO" : L"Extrair ISO");
    if (app.message.empty()) {
        if (!regular(base / g.exe)) label(app, Status, L"Selecione a pasta de uma instalação existente.");
        else if (media.empty()) label(app, Status, L"Adicione uma cópia local do jogo.");
        else label(app, Status, L"Mídia cadastrada. A identidade é verificada ao jogar.");
    } else {
        label(app, Status, app.message);
    }
    const bool ready = !app.busy();
    for (const auto id : {SelectIso, SelectFolder, Play, Extract, Settings, Saves, Dlc, Mods, SetPortFolder}) {
        EnableWindow(app.controls[id], ready);
    }
    EnableWindow(app.controls[Play], ready && (g.year == 2011 ? installed2011 : !media.empty() && !god_source) && regular(base / g.exe));
    EnableWindow(app.controls[Extract], ready && (god_source || (!installed2011 && regular(media))));
    EnableWindow(app.controls[Backend], ready && g.vulkan != nullptr);
    EnableWindow(app.controls[Dlc], ready && g.year >= 2009 && regular(base / g.exe));
    EnableWindow(app.controls[Mods], ready && (g.year == 2009 || g.year == 2011));
    ShowWindow(app.controls[Tools], g.year == 2011 ? SW_SHOW : SW_HIDE);
    EnableWindow(app.controls[Tools], ready && regular(base / installer_name));
    for (size_t i = 0; i < games.size(); ++i) EnableWindow(app.controls[SelectGame + i], ready && i != app.current);

    const auto backend = app.config.get(g.key, "Backend");
    SendMessageW(app.controls[Backend], CB_SETCURSEL, backend == "d3d12" ? 1 : backend == "vulkan" ? 2 : 0, 0);
}

void create_ui(App& app)
{
    const auto add = [&app](int id, const wchar_t* type, const wchar_t* text, DWORD style,
                           int x, int y, int width, int height) {
        HWND control = CreateWindowExW(0, type, text, WS_CHILD | WS_VISIBLE | style, x, y, width, height,
                                       app.window, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                                       GetModuleHandleW(nullptr), nullptr);
        if (id > 0) app.controls[static_cast<size_t>(id)] = control;
        SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(id == Title ? app.heading : app.font), TRUE);
        return control;
    };

    app.heading = CreateFontW(-28, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    app.font = CreateFontW(-17, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                           OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    app.background = CreateSolidBrush(RGB(23, 30, 40));
    for (size_t i = 0; i < games.size(); ++i) {
        add(SelectGame + static_cast<int>(i), L"BUTTON", std::to_wstring(games[i].year).c_str(),
            WS_TABSTOP | BS_PUSHBUTTON, 26 + 107 * static_cast<int>(i), 20, 96, 38);
    }
    add(Title, L"STATIC", L"", 0, 26, 79, 642, 39);
    add(Source, L"STATIC", L"Mídia", 0, 26, 130, 642, 24);
    add(PathText, L"STATIC", L"", SS_PATHELLIPSIS | SS_NOPREFIX, 26, 157, 638, 26);
    add(SelectIso, L"BUTTON", L"Selecionar ISO", WS_TABSTOP, 26, 193, 142, 34);
    add(SelectFolder, L"BUTTON", L"Selecionar pasta", WS_TABSTOP, 180, 193, 150, 34);
    add(Extract, L"BUTTON", L"Extrair ISO", WS_TABSTOP, 342, 193, 128, 34);
    add(SetPortFolder, L"BUTTON", L"Selecionar pasta do port", WS_TABSTOP, 482, 193, 181, 34);
    add(0, L"STATIC", L"API gráfica", 0, 26, 250, 130, 25);
    HWND combo = add(Backend, L"COMBOBOX", L"", WS_TABSTOP | CBS_DROPDOWNLIST, 26, 277, 198, 140);
    for (const auto* item : {L"Padrão do port", L"Direct3D 12", L"Vulkan"}) {
        SendMessageW(combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(item));
    }
    add(Play, L"BUTTON", L"Jogar", WS_TABSTOP | BS_DEFPUSHBUTTON, 503, 262, 160, 48);
    add(0, L"STATIC", L"Arquivos do título", 0, 26, 329, 600, 25);
    add(PortFolder, L"BUTTON", L"Port", WS_TABSTOP, 26, 357, 79, 34);
    add(Settings, L"BUTTON", L"Configuração", WS_TABSTOP, 116, 357, 119, 34);
    add(Saves, L"BUTTON", L"Saves", WS_TABSTOP, 246, 357, 79, 34);
    add(Dlc, L"BUTTON", L"DLC", WS_TABSTOP, 336, 357, 79, 34);
    add(Mods, L"BUTTON", L"Mods", WS_TABSTOP, 426, 357, 79, 34);
    add(Logs, L"BUTTON", L"Logs", WS_TABSTOP, 516, 357, 79, 34);
    add(Tools, L"BUTTON", L"Ferramentas do 2011", WS_TABSTOP, 245, 275, 207, 34);
    add(Status, L"STATIC", L"", SS_NOPREFIX, 26, 414, 637, 63);
    SetTimer(app.window, 1, 125, nullptr);
    refresh(app);
}

void process_result(App& app, const Result& item)
{
    const auto& g = games[item.game];
    if (!item.error.empty()) {
        app.message = item.error;
        return;
    }
    if (!item.success.empty()) {
        app.message = item.success;
        if (!item.profile.empty() && !select_profile(app.config, item.profile))
            app.message += L" Falha ao selecionar o perfil automaticamente.";
        return;
    }
    if (item.install) {
        if (start_install(app.config, g, item.source, app.session, app.message)) {
            app.installing = true;
            app.message = L"Instalando com o instalador do SvR 2011…";
        }
        return;
    }
    if (!remember_media(app.config, g, item.source, true)) {
        app.message = L"Falha ao gravar Collection.ini.";
    } else {
        app.current = item.game;
        if (g.year == 2011 && regular(item.source)) {
            app.message = play_media(app.config, g).empty() ? L"ISO reconhecida. Clique em Instalar ISO." :
                                                               L"ISO reconhecida. A instalação atual foi preservada.";
        } else app.message = L"Mídia reconhecida.";
    }
}

void tick(App& app)
{
    if (app.job.valid() && app.job.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
        try {
            process_result(app, app.job.get());
        } catch (const std::exception& ex) {
            app.message = L"Falha na operação. " + widen(ex.what());
        }
        refresh(app);
    }
    DWORD code = 0;
    if (!app.session.poll(code)) return;
    if (app.installing && code == 0) {
        const auto target = installed_port(app.config, app.game());
        process_result(app, {app.current, target, checked_media(target, app.game())});
    } else {
        app.message = (app.installing ? L"Instalador encerrado" : L"Sessão encerrada") +
                      std::wstring(L" com código ") + std::to_wstring(code) + L". Consulte os logs.";
    }
    if (app.minimize) ShowWindow(app.window, SW_RESTORE);
    app.minimize = false;
    app.installing = false;
    refresh(app);
}

void choose_media(App& app, bool folder)
{
    const auto chosen = folder ? pick_folder(L"Selecionar pasta com default.xex") :
        pick_file(L"Selecionar ISO ou cabeçalho Games on Demand", L"Imagens de disco\0*.iso;*.xiso\0Todos os arquivos\0*.*\0");
    if (chosen.empty()) return;
    const auto media = from_utf8(chosen);
    app.message = L"Verificando a mídia…";
    app.job = std::async(std::launch::async, [index = app.current, media]() {
        const auto inspected = collection_media::Inspect(media);
        if (!inspected) return Result{index, media, L"Mídia recusada. " + widen(inspected.error)};
        for (size_t candidate = 0; candidate < games.size(); ++candidate) {
            if (games[candidate].year == inspected.year) return Result{candidate, media, {}};
        }
        return Result{index, media, L"Título fora do catálogo."};
    });
}

void extract_selected(App& app)
{
    const auto g = app.game();
    const auto media = selected_media(app.config, g);
    if (g.year == 2011 && !collection_media::IsGamesOnDemand(media)) {
        app.message = L"Verificando a ISO…";
        app.job = std::async(std::launch::async, [index = app.current, media]() {
            return Result{index, media, checked_media(media, games[index]), true};
        });
        return;
    }
    const auto selected = pick_folder(L"Selecionar a pasta que receberá a nova subpasta do jogo");
    if (selected.empty()) return;
    const auto target = from_utf8(selected) / (std::string("SvR ") + g.key);
    app.message = L"Extraindo a imagem…";
    app.job = std::async(std::launch::async, [index = app.current, media, target]() {
        return Result{index, target, extract(games[index], media, target)};
    });
}

void open_folder(App& app, const fs::path& target)
{
    if (!make_dirs(utf8(target))) app.message = L"Falha ao abrir " + target.wstring();
    else shell_open(utf8(target));
}

void open_settings(App& app, const fs::path& base)
{
    const auto settings = base / (std::string("svr") + app.game().key + ".toml");
    if (!regular(settings)) {
        app.message = L"O port cria sua configuração ao executar pela primeira vez.";
        return;
    }
    if (reinterpret_cast<INT_PTR>(ShellExecuteW(app.window, L"open", L"notepad.exe",
        (L"\"" + settings.wstring() + L"\"").c_str(), base.c_str(), SW_SHOWNORMAL)) <= 32) {
        app.message = L"Falha ao abrir o arquivo de configuração.";
    }
}

UINT popup_choice(App& app, Control control, HMENU menu)
{
    RECT bounds{};
    GetWindowRect(app.controls[control], &bounds);
    const auto choice = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY, bounds.left, bounds.bottom,
                                       0, app.window, nullptr);
    DestroyMenu(menu);
    return choice;
}

void settings_menu(App& app, const fs::path& base)
{
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, 1, L"Abrir TOML do port");
    AppendMenuW(menu, MF_STRING, 2, L"Compartilhar teclas deste título no perfil atual");
    AppendMenuW(menu, MF_STRING, 3, L"Limpar teclas compartilhadas do perfil");
    if (app.game().year == 2011) {
        AppendMenuW(menu, MF_STRING, 4, L"Importar layouts dos controles físicos do 2011");
        AppendMenuW(menu, MF_STRING, 5, L"Limpar layouts físicos do perfil");
    }
    const auto choice = popup_choice(app, Settings, menu);
    if (choice == 1) open_settings(app, base);
    if (choice == 2) app.message = capture_controls(app.config, app.game()) ?
        L"Teclas compartilhadas para os próximos lançamentos." : L"Nenhuma tecla compatível foi importada.";
    if (choice == 3) app.message = update_config(app.config, [&](Ini& next) { next.clear_section(controls_section(next)); }) ?
        L"Teclas compartilhadas removidas." : L"Falha ao gravar Collection.ini.";
    if (choice == 4) app.message = capture_pad_layouts(app.config, app.game()) ?
        L"Layouts físicos do 2011 gravados no perfil." : L"O TOML não contém layouts físicos válidos.";
    if (choice == 5) app.message = update_config(app.config, [&](Ini& next) {
        next.clear_section("Pad2011-" + active_profile(next));
    }) ? L"Layouts físicos removidos." : L"Falha ao gravar Collection.ini.";
}

void archive_menu(App& app, Control control, const fs::path& folder)
{
    const bool backup = control == Saves;
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, 1, L"Abrir pasta");
    AppendMenuW(menu, MF_STRING | (app.busy() ? MF_GRAYED : MF_ENABLED), 2,
                backup ? L"Fazer backup de saves" : L"Exportar última sessão");
    if (!backup && app.game().year == 2011)
        AppendMenuW(menu, MF_STRING | (app.busy() ? MF_GRAYED : MF_ENABLED), 7, L"Exportar com minidumps do port");
    std::vector<std::string> profiles;
    const auto profile = active_profile(app.config);
    if (backup) {
        AppendMenuW(menu, MF_STRING, 3, L"Restaurar ZIP em novo perfil");
        AppendMenuW(menu, MF_STRING, 4, L"Importar dados de outra instalação em novo perfil");
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING, 5, L"Criar e selecionar perfil");
        AppendMenuW(menu, MF_STRING | (profile.empty() ? MF_CHECKED : 0), 6, L"Dados da instalação");
        std::error_code error;
        for (fs::directory_iterator entry(root() / L"profiles", error), end; !error && entry != end; entry.increment(error)) {
            auto name = utf8(entry->path().filename());
            constexpr std::string_view suffix = "-player";
            if (!entry->is_directory(error) || name.size() <= suffix.size() ||
                name.compare(name.size() - suffix.size(), suffix.size(), suffix) != 0) continue;
            name.resize(name.size() - suffix.size());
            if (valid_profile(name)) profiles.push_back(name);
        }
        std::sort(profiles.begin(), profiles.end());
        for (size_t i = 0; i < profiles.size(); ++i)
            AppendMenuW(menu, MF_STRING | (profile == profiles[i] ? MF_CHECKED : 0), 100 + i, widen(profiles[i]).c_str());
    }
    const auto choice = popup_choice(app, control, menu);
    if (choice == 1) open_folder(app, folder);
    if (app.busy()) return;
    const auto g = app.game();
    auto new_profile = session_stamp();
    if (backup && (choice == 5 || choice == 6 || choice >= 100)) {
        if (choice == 6) new_profile.clear();
        if (choice >= 100) new_profile = profiles.at(choice - 100);
        app.message = select_profile(app.config, new_profile) ?
            (new_profile.empty() ? L"Usando dados da instalação." : L"Perfil ativo: " + widen(new_profile)) :
            L"Falha ao selecionar perfil.";
        return;
    }
    if (backup && (choice == 3 || choice == 4)) {
        const auto source = choice == 3 ? pick_file(L"Selecionar ZIP de saves", L"ZIP\0*.zip\0") :
            pick_folder(L"Selecionar pasta do port de origem");
        if (source.empty()) return;
        app.message = L"Importando saves…";
        app.job = std::async(std::launch::async, [g, new_profile, source] {
            return Result{0, {}, import_saves(g, new_profile, from_utf8(source)), false,
                          L"Saves importados no perfil " + widen(new_profile), new_profile};
        });
        return;
    }
    if (choice != 2 && choice != 7) return;
    const auto output = archive_path(g, backup);
    const auto port = profile.empty() ? installed_port(app.config, g) : profile_title(profile, g);
    app.message = L"Preparando ZIP…";
    app.job = std::async(std::launch::async, [g, port, output, backup, profile, include_dumps = choice == 7] {
        const auto error = backup ? backup_saves(g.year, port, output, !profile.empty()) :
            export_session(title_logs(g), output, include_dumps);
        return Result{0, {}, error, false, L"ZIP criado em " + output.wstring()};
    });
}

void dlc_menu(App& app, const Game& g, const fs::path& base)
{
    if (g.year < 2009 || !regular(base / g.exe)) return;
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, 1, L"Abrir pasta de importação");
    AppendMenuW(menu, MF_STRING, 2, L"Adicionar pacote STFS");
    if (g.year == 2011) AppendMenuW(menu, MF_STRING, 3, L"Abrir DLC instalado");
    RECT bounds{};
    GetWindowRect(app.controls[Dlc], &bounds);
    const auto choice = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY, bounds.left, bounds.bottom,
                                       0, app.window, nullptr);
    DestroyMenu(menu);
    if (choice == 1) open_folder(app, dlc_inbox(g, base));
    if (choice == 3) {
        const auto profile = active_profile(app.config);
        open_folder(app, (profile.empty() ? base : profile_title(profile, g)) /
                    LR"(UserData\0000000000000000\5451085D\00000002)");
    }
    if (choice != 2) return;
    const auto source = pick_file(L"Selecionar pacote STFS do título", L"Pacotes STFS\0*.*\0");
    if (source.empty()) return;
    app.message = L"Copiando pacote…";
    app.job = std::async(std::launch::async, [g, base, source] {
        return Result{0, {}, import_dlc(g, base, from_utf8(source)), false,
                      L"Pacote adicionado. O port processará o DLC ao iniciar."};
    });
}

void command(App& app, int id, int notify)
{
    if (id == Logs) {
        archive_menu(app, Logs, title_logs(app.game()));
        refresh(app);
        return;
    }
    if (id == PortFolder) {
        open_folder(app, installed_port(app.config, app.game()));
        refresh(app);
        return;
    }
    if (app.busy()) return;
    if (id >= SelectGame && id < SelectGame + static_cast<int>(games.size())) {
        app.current = static_cast<size_t>(id - SelectGame);
        if (update_config(app.config, [&](Ini& next) { next.seti("Launcher", "Title", app.game().year); })) {
            app.message.clear();
        } else app.message = L"Falha ao gravar Collection.ini.";
        refresh(app);
        return;
    }

    const auto& g = app.game();
    const auto base = installed_port(app.config, g);
    switch (id) {
    case SelectIso: choose_media(app, false); break;
    case SelectFolder: choose_media(app, true); break;
    case SetPortFolder: {
        const auto folder = pick_folder(L"Selecionar a pasta do executável deste título");
        if (folder.empty()) break;
        app.message = remember_port(app.config, g, from_utf8(folder));
        if (app.message.empty()) app.message = L"Instalação vinculada em " + installed_port(app.config, g).wstring();
        break;
    }
    case Extract: extract_selected(app); break;
    case Settings: settings_menu(app, base); break;
    case Saves: {
        const auto profile = active_profile(app.config);
        const auto save_base = profile.empty() ? base : profile_title(profile, g);
        const auto folder = g.year != 2011 ? L"userdata" : profile.empty() ? L"Saves" : L"UserData/Saves";
        archive_menu(app, Saves, save_base / folder);
        break;
    }
    case Dlc: dlc_menu(app, g, base); break;
    case Mods: open_folder(app, base / (g.year == 2011 ? "Mods" : "mods")); break;
    case Tools:
        if (app.session.start(base / installer_name, {}, log_dir(g), app.message)) {
            app.message = L"Ferramentas do SvR 2011 em execução…";
            app.minimize = true;
            ShowWindow(app.window, SW_MINIMIZE);
        }
        break;
    case Play:
        if (launch(app.config, g, app.session, app.message)) {
            if (app.message.empty()) app.message = L"Jogo em execução…";
            app.minimize = true;
            ShowWindow(app.window, SW_MINIMIZE);
        }
        break;
    case Backend:
        if (notify == CBN_SELCHANGE) {
            const auto choice = SendMessageW(app.controls[Backend], CB_GETCURSEL, 0, 0);
            if (!remember_backend(app.config, g, choice == 1 ? "d3d12" : choice == 2 ? "vulkan" : ""))
                app.message = L"Falha ao gravar Collection.ini.";
        }
        break;
    default: return;
    }
    refresh(app);
}

void poll_controller(App& app)
{
    XINPUT_STATE state{};
    const WORD buttons = XInputGetState(0, &state) == ERROR_SUCCESS ? state.Gamepad.wButtons : 0;
    const WORD pressed = static_cast<WORD>(buttons & ~app.pad_buttons);
    app.pad_buttons = buttons;
    if (!pressed || app.busy() || GetForegroundWindow() != app.window) return;
    if (pressed & XINPUT_GAMEPAD_LEFT_SHOULDER) {
        command(app, SelectGame + static_cast<int>((app.current + games.size() - 1) % games.size()), 0);
    } else if (pressed & XINPUT_GAMEPAD_RIGHT_SHOULDER) {
        command(app, SelectGame + static_cast<int>((app.current + 1) % games.size()), 0);
    } else if (pressed & (XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_DOWN |
                          XINPUT_GAMEPAD_DPAD_LEFT | XINPUT_GAMEPAD_DPAD_RIGHT)) {
        const bool previous = (pressed & (XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_LEFT)) != 0;
        const HWND next = GetNextDlgTabItem(app.window, GetFocus(), previous);
        if (next) SetFocus(next);
    } else if ((pressed & XINPUT_GAMEPAD_A) && GetFocus() != app.controls[Backend]) {
        const HWND control = GetFocus();
        if (control && IsChild(app.window, control) && IsWindowEnabled(control)) SendMessageW(control, BM_CLICK, 0, 0);
    } else if ((pressed & XINPUT_GAMEPAD_A) && IsWindowEnabled(app.controls[Backend])) {
        const auto previous = SendMessageW(app.controls[Backend], CB_GETCURSEL, 0, 0);
        SendMessageW(app.controls[Backend], CB_SETCURSEL, static_cast<WPARAM>((previous + 1) % 3), 0);
        command(app, Backend, CBN_SELCHANGE);
    }
}

LRESULT CALLBACK window_proc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    auto* app = reinterpret_cast<App*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        const auto* create = reinterpret_cast<CREATESTRUCTW*>(lparam);
        app = static_cast<App*>(create->lpCreateParams);
        app->window = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(app));
    }
    if (!app) return DefWindowProcW(hwnd, message, wparam, lparam);
    switch (message) {
    case WM_CREATE: create_ui(*app); return 0;
    case WM_COMMAND: command(*app, LOWORD(wparam), HIWORD(wparam)); return 0;
    case WM_TIMER:
        tick(*app);
        poll_controller(*app);
        return 0;
    case WM_CTLCOLORSTATIC: {
        auto dc = reinterpret_cast<HDC>(wparam);
        SetTextColor(dc, RGB(238, 242, 248));
        SetBkMode(dc, TRANSPARENT);
        return reinterpret_cast<LRESULT>(app->background);
    }
    case WM_ERASEBKGND: {
        RECT region{};
        GetClientRect(hwnd, &region);
        FillRect(reinterpret_cast<HDC>(wparam), &region, app->background);
        return 1;
    }
    case WM_CLOSE:
        if (app->busy()) {
            MessageBoxW(hwnd, L"Aguarde o fim da operação em andamento.", L"WWE Collection", MB_OK | MB_ICONINFORMATION);
            return 0;
        }
        break;
    case WM_DESTROY:
        KillTimer(hwnd, 1);
        PostQuitMessage(0);
        return 0;
    default: break;
    }
    return DefWindowProcW(hwnd, message, wparam, lparam);
}

int gui(App& app, HINSTANCE instance, int show)
{
    WNDCLASSW wc{};
    wc.hInstance = instance;
    wc.lpszClassName = L"WweCollection";
    wc.lpfnWndProc = window_proc;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    if (!RegisterClassW(&wc)) return 1;
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT size{0, 0, 690, 490};
    AdjustWindowRect(&size, style, FALSE);
    HWND window = CreateWindowExW(WS_EX_CONTROLPARENT, wc.lpszClassName, L"WWE SmackDown vs. Raw Collection",
                                  style, CW_USEDEFAULT, CW_USEDEFAULT, size.right - size.left, size.bottom - size.top,
                                  nullptr, nullptr, instance, &app);
    if (!window) return 1;
    ShowWindow(window, show);
    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        if (IsDialogMessageW(window, &message)) continue;
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    DeleteObject(app.heading);
    DeleteObject(app.font);
    DeleteObject(app.background);
    return static_cast<int>(message.wParam);
}

// RecompLauncher (prepare do recomplauncher.json): sem janela, linhas "progress <0-1> <texto>" na saida padrao.
// --prepare --iso2011=<ISO> instala o 2011 pelo --install do proprio instalador do port (sem janela; retoma uma copia
// interrompida, mantendo os arquivos ja completos). Sem a ISO do 2011 (o Easy Setup de 2008-2010) ou com o 2011 ja
// instalado, nada a fazer.
void prepare_print(const std::string& line)
{
    const HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD written = 0;
    if (out && out != INVALID_HANDLE_VALUE) WriteFile(out, (line + "\n").data(), DWORD(line.size() + 1), &written, nullptr);
}

int prepare(Ini& config, int argc, wchar_t** argv)
{
    const auto& g = games[3];
    if (argc == 3 && wcsncmp(argv[2], L"--iso2011=", 10) != 0) return 2;
    std::error_code fs_error;
    const auto iso = argc == 3 && argv[2][10] ? fs::absolute(argv[2] + 10, fs_error) : fs::path{};
    const auto target = installed_port(config, g);
    const auto marker = target / L"collection-2011-install.done";   // gravado so depois de uma instalacao completa
    const bool installed = checked_media(target, g).empty();
    if (installed && (iso.empty() || regular(marker) || !regular(iso))) {
        prepare_print("progress 1 Already installed");
        return remember_media(config, g, target) ? 0 : 4;
    }
    if (iso.empty()) {
        prepare_print("progress 1 Nothing to set up");
        return 0;
    }
    if (fs_error || !regular(iso) || collection_media::IsGamesOnDemand(iso) || !checked_media(iso, g).empty()) {
        prepare_print("wrong-input disc2011 This isn't a disc image of SmackDown vs. Raw 2011 for Xbox 360 (USA/Europe).");
        return 3;
    }
    const auto installer = target / installer_name;
    if (!regular(installer) || !regular(target / g.exe)) {
        prepare_print("The 2011 port or its installer (SvR2011 Launcher.exe) is missing from " + utf8(target) +
                      ". Reinstall the Collection.");
        return 5;
    }
    fs::remove(marker, fs_error);

    SECURITY_ATTRIBUTES inherit{sizeof inherit, nullptr, TRUE};
    HANDLE read = nullptr, write = nullptr;
    if (!CreatePipe(&read, &write, &inherit, 0)) return 5;
    SetHandleInformation(read, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW startup{};
    startup.cb = sizeof startup;
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdOutput = startup.hStdError = write;
    startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    std::wstring command = L"\"" + installer.wstring() + L"\" --install \"" + iso.wstring() + L"\" \"" +
                           target.wstring() + L"\"";
    PROCESS_INFORMATION child{};
    prepare_print("progress 0 Installing SmackDown vs. Raw 2011 from your disc image");
    const bool started = CreateProcessW(installer.c_str(), command.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW,
                                        nullptr, target.c_str(), &startup, &child) != 0;
    CloseHandle(write);
    if (!started) {
        CloseHandle(read);
        prepare_print("The 2011 port's installer could not start.");
        return 5;
    }
    CloseHandle(child.hThread);
    // O instalador escreve "<pct>%  <copiado> / <total> MB ..." a cada 2 s e uma linha de resultado no fim.
    std::string pending, last;
    char chunk[4096];
    DWORD got = 0;
    while (ReadFile(read, chunk, sizeof chunk, &got, nullptr) && got) {
        pending.append(chunk, got);
        for (size_t end; (end = pending.find('\n')) != std::string::npos; pending.erase(0, end + 1)) {
            auto line = pending.substr(0, end);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            last = line;
            const auto percent = line.find('%');
            int value = -1;
            if (percent != std::string::npos && percent <= 3) {
                try { value = std::stoi(line.substr(0, percent)); } catch (const std::exception&) {}
            }
            if (value >= 0 && value <= 100) {
                const auto rest = line.find_first_not_of(' ', percent + 1);
                prepare_print("progress " + std::to_string(value / 100.0).substr(0, 4) + " Copying the disc: " +
                              (rest == std::string::npos ? std::string{} : line.substr(rest)));
            } else prepare_print(line);
        }
    }
    CloseHandle(read);
    WaitForSingleObject(child.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(child.hProcess, &code);
    CloseHandle(child.hProcess);
    if (code != 0 || !checked_media(target, g).empty()) {
        prepare_print("The 2011 installation stopped" + (last.empty() ? std::string(".") : ": " + last));
        return code ? static_cast<int>(code) : 3;
    }
    write_file(utf8(marker), "1\n");
    if (!remember_media(config, g, target)) return 4;
    prepare_print("progress 1 Installed");
    return 0;
}

int headless(Ini& config, int argc, wchar_t** argv)
{
    if (argc == 2 && std::wstring(argv[1]) == L"--check") return 0;
    if ((argc == 2 || argc == 3) && std::wstring(argv[1]) == L"--prepare") return prepare(config, argc, argv);
    if (argc < 3) return 2;
    const std::wstring operation = argv[1];
    const std::wstring year = argv[2];
    if (operation == L"--profile" && argc == 3)
        return select_profile(config, year == L"default" ? "" : narrow(year)) ? 0 : 4;
    for (const auto& g : games) {
        if (year != std::to_wstring(g.year)) continue;
        if (operation == L"--check" && argc == 3) return checked_media(play_media(config, g), g).empty() ? 0 : 3;
        if (operation == L"--set-port" && argc == 4) return remember_port(config, g, argv[3]).empty() ? 0 : 4;
        if (operation == L"--set-backend" && argc == 4 && g.vulkan) {
            const std::wstring backend = argv[3];
            if (backend != L"default" && backend != L"d3d12" && backend != L"vulkan") return 2;
            return remember_backend(config, g, backend == L"default" ? "" : narrow(backend)) ? 0 : 4;
        }
        if (argc == 3 && operation == L"--backup-saves") {
            const auto profile = active_profile(config);
            const auto port = profile.empty() ? installed_port(config, g) : profile_title(profile, g);
            return backup_saves(g.year, port, archive_path(g, true), !profile.empty()).empty() ? 0 : 7;
        }
        if (argc == 5 && operation == L"--import-saves" && valid_profile(narrow(argv[3])))
            return import_saves(g, narrow(argv[3]), argv[4]).empty() ? 0 : 7;
        if (argc == 3 && operation == L"--sync-controls")
            return capture_controls(config, g) ? 0 : 4;
        if (argc == 3 && operation == L"--sync-pad-layouts")
            return capture_pad_layouts(config, g) ? 0 : 4;
        if (argc == 3 && operation == L"--export-session")
            return export_session(title_logs(g), archive_path(g, false)).empty() ? 0 : 7;
        if (argc == 3 && operation == L"--export-crash" && g.year == 2011)
            return export_session(title_logs(g), archive_path(g, false), true).empty() ? 0 : 7;
        if (argc == 4 && operation == L"--import-dlc" && g.year >= 2009) {
            const auto port = installed_port(config, g);
            return regular(port / g.exe) && import_dlc(g, port, argv[3]).empty() ? 0 : 8;
        }
        if (operation == L"--set-media" && argc == 4) {
            std::error_code error;
            const auto media = fs::absolute(argv[3], error);
            if (error || !checked_media(media, g).empty()) return 3;
            return remember_media(config, g, media) ? 0 : 4;
        }
        if ((operation == L"--launch" || operation == L"--launch-experimental-menu" ||
             operation == L"--launch-cogbox-menu") && argc == 3) {
            const bool can_restart = operation == L"--launch-cogbox-menu";
            const bool experimental = can_restart || operation == L"--launch-experimental-menu";
            const auto port = installed_port(config, g);
            if (can_restart && (!g.vulkan || !regular(port / L"collection-menu-v2") ||
                                !regular(port / g.vulkan))) return 5;
            auto launch_config = config;
            for (;;) {
                Session session;
                std::wstring error;
                auto session_config = launch_config;
                if (!launch(session_config, g, session, error, experimental, can_restart)) return 5;
                const auto code = session.wait();
                if (!experimental || code != 0) return static_cast<int>(code);

                std::string change;
                const auto log = session.log_directory();
                if (!read_file(utf8(log / L"menu-changes.txt"), change, 128) ||
                    (change != "Backend=auto\n" && change != "Backend=d3d12\n" &&
                     change != "Backend=vulkan\n")) return 0;
                const auto value = change == "Backend=auto\n" ? std::string{} : change.substr(8, change.size() - 9);
                const auto previous = launch_config.get(g.key, "Backend");
                if (!remember_backend(config, g, value)) return 4;
                std::string restart;
                if (!can_restart || previous == value ||
                    !read_file(utf8(log / L"menu-restart.flag"), restart, 8) || restart != "1\n") return 0;
                launch_config.set(g.key, "Backend", value);
            }
        }
        if (operation == L"--extract" && argc == 5) {
            return extract(g, argv[3], argv[4]).empty() ? 0 : 6;
        }
        if (operation == L"--install" && argc == 4 && g.year == 2011) {
            std::error_code fs_error;
            const auto iso = fs::absolute(argv[3], fs_error);
            if (fs_error || !checked_media(iso, g).empty()) return 3;
            Session session;
            std::wstring error;
            if (!start_install(config, g, iso, session, error)) return 5;
            const auto code = session.wait();
            if (code != 0) return static_cast<int>(code);
            const auto target = installed_port(config, g);
            if (!checked_media(target, g).empty()) return 3;
            return remember_media(config, g, target) ? 0 : 4;
        }
        return 2;
    }
    return 2;
}
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show)
{
    App app;
    const auto config_path = root() / L"Collection.ini";
    if (!app.config.load(utf8(config_path)) && regular(config_path)) {
        MessageBoxW(nullptr, L"Falha ao ler Collection.ini.", L"WWE Collection", MB_OK | MB_ICONERROR);
        return 4;
    }
    int argc = 0;
    wchar_t** argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return 2;
    if (argc > 1) {
        int result = 1;
        try { result = headless(app.config, argc, argv); } catch (const std::exception&) {}
        LocalFree(argv);
        return result;
    }
    LocalFree(argv);
    const auto year = app.config.geti("Launcher", "Title", games.front().year);
    for (size_t i = 0; i < games.size(); ++i) {
        if (games[i].year == year) app.current = i;
    }
    return gui(app, instance, show);
}
