#include "session.h"
#include "cogbox/util.h"

#include <array>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

namespace {
constexpr wchar_t expected_argument[] = L"pasta com espaços\\aspas \"duplas\"\\";

int simulate_game(int argc, wchar_t** argv, const fs::path& self)
{
    if (argc != 4 || std::wstring(argv[2]) != expected_argument || fs::current_path() != self.parent_path()) return 21;
    const auto command_line = L"\"" + self.wstring() + L"\" --renderer \"" + argv[3] + L"\"";
    auto command = command_line;
    STARTUPINFOW startup{};
    startup.cb = sizeof startup;
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(self.c_str(), command.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr,
                        &startup, &process)) return 22;
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return 37;
}

bool synthetic_xex(const fs::path& path, DWORD title)
{
    std::array<char, 4096> bytes{};
    const auto be32 = [&bytes](size_t offset, DWORD value) {
        for (unsigned i = 0; i < 4; ++i) bytes[offset + i] = static_cast<char>(value >> (24 - i * 8));
    };
    be32(0, 0x58455832);
    be32(8, 0x1000);
    be32(0x14, 1);
    be32(0x18, 0x00040006);
    be32(0x1c, 0x100);
    be32(0x100, 0x5E35F037);
    be32(0x10c, title);
    bytes[0x112] = 1;
    bytes[0x113] = 1;
    std::ofstream output(path, std::ios::binary);
    return static_cast<bool>(output.write(bytes.data(), bytes.size()));
}

int test_association(const fs::path& self, const fs::path& collection)
{
    const auto base = fs::canonical(fs::current_path());
    const auto work = base / (L"Teste associação " + std::to_wstring(GetCurrentProcessId()));
    if (!fs::create_directory(work)) return 1;
    const auto launcher = work / L"collection";
    const auto port = work / L"port existente";
    const auto game = work / L"mídia independente";
    const auto settings = port / L"svr2008.toml";
    fs::create_directories(launcher);
    fs::create_directories(port / L"assets");
    fs::create_directory(game);
    fs::copy_file(collection, launcher / L"Collection.exe");
    fs::copy_file(self, port / L"svr2008.exe");
    fs::copy_file(self, port / L"svr2008_vulkan.exe");
    const bool setup = synthetic_xex(port / L"assets" / L"default.xex", 0x54510826) &&
                       synthetic_xex(game / L"default.xex", 0x5451080B) &&
                       write_file(narrow((port / L"svr2008-game.txt").wstring()), narrow(game.wstring())) &&
                       write_file(narrow(settings.wstring()), "input_backend = \"xinput\"\r\n");
    const auto call = [&](const wchar_t* log, const std::vector<std::wstring>& args) {
        Session session;
        std::wstring error;
        if (!session.start(launcher / L"Collection.exe", args, work / log, error)) {
            std::wcerr << error << '\n';
            return static_cast<DWORD>(-1);
        }
        return session.wait();
    };
    std::string persisted;
    std::string untouched;
    const bool passed = setup &&
        call(L"set-port", {L"--set-port", L"2008", port.wstring()}) == 0 &&
        call(L"invalid-port", {L"--set-port", L"2009", port.wstring()}) != 0 &&
        call(L"set-vulkan", {L"--set-backend", L"2008", L"vulkan"}) == 0 &&
        call(L"set-other", {L"--set-backend", L"2009", L"d3d12"}) == 0 &&
        call(L"invalid-backend", {L"--set-backend", L"2011", L"vulkan"}) != 0 &&
        call(L"check", {L"--check", L"2008"}) == 0 &&
        call(L"launch", {L"--launch", L"2008"}) == 41 &&
        read_file(narrow((launcher / L"Collection.ini").wstring()), persisted) &&
        persisted.find("PortFolder = " + narrow(port.wstring())) != std::string::npos &&
        persisted.find("Backend = vulkan") != std::string::npos &&
        persisted.find("Backend = d3d12") != std::string::npos &&
        persisted.find("[LastPlayed]") != std::string::npos &&
        read_file(narrow(settings.wstring()), untouched) && untouched == "input_backend = \"xinput\"\r\n" &&
        write_file(narrow(settings.wstring()), "keybind_lstick_up = \"W\"\r\nkeybind_x = \"MouseLeft\"\r\n") &&
        call(L"new-profile", {L"--profile", L"fixture"}) == 0 &&
        call(L"share-controls", {L"--sync-controls", L"2008"}) == 0 &&
        call(L"profile-launch", {L"--launch", L"2008"}) == 41 &&
        fs::is_directory(launcher / L"profiles" / L"fixture-player" / L"2008" / L"userdata") &&
        call(L"menu-unavailable", {L"--launch-experimental-menu", L"2008"}) == 5 &&
        write_file(narrow((port / L"collection-menu-v1").wstring()), "1\n") &&
        call(L"menu", {L"--launch-experimental-menu", L"2008"}) == 0 &&
        read_file(narrow((launcher / L"Collection.ini").wstring()), persisted) &&
        persisted.find("Backend = vulkan") == std::string::npos;
    const auto resolved = fs::canonical(work);
    if (resolved == work && resolved.parent_path() == base) fs::remove_all(resolved);
    if (passed) return 0;
    std::cerr << "External-port association or installation preservation failed.\n";
    return 1;
}
}

int wmain(int argc, wchar_t** argv)
{
    const auto self = fs::absolute(argv[0]).lexically_normal();
    if (self.stem() == L"svr2011") {
        const auto reports = self.parent_path() / L"UserData" / L"crashes";
        fs::create_directories(reports);
        std::ofstream report(reports / L"crash_fixture.txt");
        return report << "native crash details\n" ? 31 : 29;
    }
    if (self.stem() == L"SvR2011 Launcher") {
        if (argc != 4 || std::wstring(argv[1]) != L"--install" ||
            fs::path(argv[3]) != self.parent_path() || fs::current_path() != self.parent_path()) return 33;
        std::ifstream image(fs::path(argv[2]), std::ios::binary);
        image.seekg(34 * 2048);
        std::ofstream output(fs::path(argv[3]) / L"default.xex", std::ios::binary);
        output << image.rdbuf();  // synthetic image created by the Stage 2 test
        return output ? 0 : 34;
    }
    if (self.stem() == L"SvR2011 Updater") {
        if (argc != 4 || std::wstring(argv[1]) != L"--update-zip" ||
            !fs::is_regular_file(argv[2]) || fs::path(argv[3]) != self.parent_path() ||
            fs::current_path() != self.parent_path()) return 29;
        std::ofstream marker(self.parent_path() / L"native-update-marker.txt");
        return marker << "native update delegated\n" ? 0 : 29;
    }
    const auto stem = self.stem().wstring();
    if (stem == L"svr2008_vulkan" || stem == L"svr2009_vulkan" || stem == L"svr2010_vulkan") {
        return argc >= 3 && std::wstring(argv[2]) == L"--svr_graphics_api=vulkan" ? 0 : 32;
    }
    if (stem == L"svr2008" || stem == L"svr2009" || stem == L"svr2010") {
        wchar_t menu_file[32768];
        const auto menu_size = GetEnvironmentVariableW(L"WWE_COLLECTION_MENU", menu_file, static_cast<DWORD>(std::size(menu_file)));
        if (menu_size && menu_size < std::size(menu_file)) {
            const fs::path menu(menu_file);
            std::string declared;
            if (!read_file(narrow(menu.wstring()), declared) ||
                declared.find("schema=1\r\ngame=" + narrow(stem.substr(3)) + "\r\n") == std::string::npos) return 30;
            const auto log = menu.parent_path();
            if (fs::is_regular_file(self.parent_path() / L"collection-menu-v2")) {
                return write_file(narrow((log / L"menu-changes.txt").wstring()), "Backend=vulkan\n") &&
                    write_file(narrow((log / L"menu-restart.flag").wstring()), "1\n") ? 0 : 30;
            }
            return write_file(narrow((log / L"menu-changes.txt").wstring()), "Backend=d3d12\n") ? 0 : 30;
        }
    }
    if (stem == L"svr2008") {
        const auto media = self.parent_path().parent_path() / L"mídia independente";
        if ((argc != 4 && argc != 6) || std::wstring(argv[1]) != L"--game_data_root=" + media.wstring() ||
            std::wstring(argv[2]) != L"--svr_graphics_api=vulkan" ||
            fs::current_path() != self.parent_path() || !fs::is_regular_file(self.parent_path() / L"svr2008.toml")) return 24;
        if (argc == 6 && (std::wstring(argv[3]) != L"--user_data_root=" +
            (self.parent_path().parent_path() / LR"(collection\profiles\fixture-player\2008\userdata)").wstring() ||
            std::wstring(argv[4]) != L"--keybind_lstick_up=W")) return 27;
        const std::wstring log_arg = argv[argc - 1];
        const std::wstring prefix = L"--log_file=";
        if (log_arg.compare(0, prefix.size(), prefix) != 0) return 25;
        const fs::path log_path = log_arg.substr(prefix.size());
        if (log_path.filename() != L"game.log" || !fs::is_regular_file(log_path.parent_path() / L"args.txt")) return 26;
        return 41;
    }
    if (argc == 3 && std::wstring(argv[1]) == L"--association") return test_association(self, argv[2]);
    if (argc > 1 && std::wstring(argv[1]) == L"--port") return simulate_game(argc, argv, self);
    if (argc == 3 && std::wstring(argv[1]) == L"--verify-env") {
        wchar_t data[32768];
        const auto length = GetEnvironmentVariableW(L"SVR2011_USER_DATA", data, static_cast<DWORD>(std::size(data)));
        return length && length < std::size(data) && std::wstring(data) == argv[2] ? 0 : 28;
    }
    if (argc == 3 && std::wstring(argv[1]) == L"--renderer") {
        Sleep(600);
        std::ofstream marker(fs::path(argv[2]), std::ios::binary);
        return marker << "renderer finished\n" ? 0 : 23;
    }
    const auto path = fs::current_path() / (L"collection session " + std::to_wstring(GetCurrentProcessId()) +
                                            L"-" + std::to_wstring(GetTickCount64()));
    const auto marker = path / L"descendant.txt";
    Session session;
    std::wstring error;
    const auto user_data = path / L"Perfil 2011";
    if (!session.start(self, {L"--verify-env", user_data.wstring()}, path / L"2011", error, user_data) ||
        session.wait() != 0) return 1;
    for (const auto* name : {L"system.txt", L"result.txt", L"args.txt", L"session.txt"}) fs::remove(path / L"2011" / name);
    fs::remove(path / L"2011");
    const auto crash_fixture = path / L"svr2011.exe";
    const auto crash_logs = path / L"crash-session";
    fs::copy_file(self, crash_fixture);
    if (!session.start(crash_fixture, {}, crash_logs, error) || session.wait() != 31 ||
        !fs::is_regular_file(crash_logs / L"crash_fixture.txt")) return 1;
    for (const auto* name : {L"system.txt", L"result.txt", L"args.txt", L"session.txt", L"crash_fixture.txt"}) fs::remove(crash_logs / name);
    fs::remove(crash_logs);
    fs::remove(crash_fixture);
    fs::remove(path / L"UserData/crashes/crash_fixture.txt");
    fs::remove(path / L"UserData/crashes");
    fs::remove(path / L"UserData");
    if (!session.start(self, {L"--port", expected_argument, marker.wstring()}, path, error)) {
        std::wcerr << error << '\n';
        return 1;
    }
    const auto code = session.wait();
    std::string result;
    const bool passed = code == 37 && fs::is_regular_file(marker) &&
                        read_file(narrow((path / L"result.txt").wstring()), result) &&
                        result.find("exit_code=37") == 0;
    const bool log_found = fs::is_regular_file(path / L"args.txt") && fs::is_regular_file(path / L"system.txt");
    for (const auto* name : {L"descendant.txt", L"result.txt", L"args.txt", L"system.txt", L"session.txt",
                             L"Collection.update.lock"}) fs::remove(path / name);
    fs::remove(path);
    if (passed && log_found) return 0;
    std::cerr << "Invalid session status, descendant completion, or log. Exit " << code << '\n';
    return 1;
}
