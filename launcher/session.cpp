// Process supervision adapted from COGBox play.cpp (MIT, copyright 2026 Shagg).
#include "session.h"
#include "cogbox/util.h"

#include <fstream>
#include <algorithm>
#include <memory>

namespace {
// Local system description follows the diagnostic categories in COGBox report.cpp.
void write_system_info(const std::filesystem::path& folder)
{
    SYSTEM_INFO cpu{};
    GetNativeSystemInfo(&cpu);
    MEMORYSTATUSEX memory{};
    memory.dwLength = sizeof(memory);
    std::ofstream report(folder / L"system.txt");
    report << "architecture=" << cpu.wProcessorArchitecture << "\nlogical_processors=" << cpu.dwNumberOfProcessors << '\n';
    if (GlobalMemoryStatusEx(&memory)) report << "physical_memory_bytes=" << memory.ullTotalPhys << '\n';
    DWORD build_bytes = 0;
    if (RegGetValueW(HKEY_LOCAL_MACHINE, LR"(SOFTWARE\Microsoft\Windows NT\CurrentVersion)", L"CurrentBuildNumber",
                     RRF_RT_REG_SZ, nullptr, nullptr, &build_bytes) == ERROR_SUCCESS && build_bytes <= 128) {
        wchar_t build[64]{};
        if (RegGetValueW(HKEY_LOCAL_MACHINE, LR"(SOFTWARE\Microsoft\Windows NT\CurrentVersion)", L"CurrentBuildNumber",
                         RRF_RT_REG_SZ, nullptr, build, &build_bytes) == ERROR_SUCCESS)
            report << "windows_build=" << narrow(build) << '\n';
    }
    for (DWORD index = 0;; ++index) {
        DISPLAY_DEVICEW adapter{};
        adapter.cb = sizeof(adapter);
        if (!EnumDisplayDevicesW(nullptr, index, &adapter, 0)) break;
        if (!(adapter.StateFlags & DISPLAY_DEVICE_MIRRORING_DRIVER))
            report << "display_adapter=" << narrow(adapter.DeviceString) << '\n';
    }
}

void collect_crashes(const std::filesystem::path& source, const std::filesystem::path& destination,
                     std::filesystem::file_time_type since)
{
    namespace fs = std::filesystem;
    const auto attributes = GetFileAttributesW(source.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_REPARSE_POINT)) return;
    std::error_code error;
    for (fs::directory_iterator it(source, error), end; !error && it != end; it.increment(error)) {
        const auto& path = it->path();
        const auto attrs = GetFileAttributesW(path.c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY)) ||
            path.filename().wstring().compare(0, 6, L"crash_") != 0 ||
            (path.extension() != L".txt" && path.extension() != L".dmp")) continue;
        std::error_code file_error;
        if (fs::last_write_time(path, file_error) < since || file_error) continue;
        fs::copy_file(path, destination / path.filename(), fs::copy_options::skip_existing, file_error);
    }
}

std::wstring quote(const std::wstring& value)
{
    std::wstring result = L"\"";
    size_t backslashes = 0;
    for (wchar_t ch : value) {
        if (ch == L'\\') {
            ++backslashes;
            continue;
        }
        result.append(backslashes * (ch == L'"' ? 2 : 1), L'\\');
        if (ch == L'"') result.push_back(L'\\');
        result.push_back(ch);
        backslashes = 0;
    }
    result.append(backslashes * 2, L'\\');
    return result + L'"';
}
}

Session::~Session()
{
    if (process_) CloseHandle(process_);
    if (job_) CloseHandle(job_);
    if (update_lock_ != INVALID_HANDLE_VALUE) CloseHandle(update_lock_);
}

bool Session::start(const std::filesystem::path& executable, const std::vector<std::wstring>& arguments,
                    const std::filesystem::path& log_directory, std::wstring& error,
                    const std::filesystem::path& user_data_2011,
                    const std::filesystem::path& experimental_menu)
{
    if (process_) {
        error = L"Já existe uma sessão em andamento.";
        return false;
    }
    std::wstring command = quote(executable.wstring());
    for (const auto& argument : arguments) command += L" " + quote(argument);
    std::vector<wchar_t> environment;
    if (!user_data_2011.empty() || !experimental_menu.empty()) {
        auto* inherited = GetEnvironmentStringsW();
        if (!inherited) { error = L"Falha ao obter o ambiente da sessão."; return false; }
        std::unique_ptr<wchar_t, decltype(&FreeEnvironmentStringsW)> guard(inherited, FreeEnvironmentStringsW);
        std::vector<std::wstring> entries;
        constexpr wchar_t key[] = L"SVR2011_USER_DATA=";
        constexpr wchar_t menu_key[] = L"WWE_COLLECTION_MENU=";
        for (auto* item = inherited; *item; item += wcslen(item) + 1) {
            if ((!user_data_2011.empty() && _wcsnicmp(item, key, std::size(key) - 1) == 0) ||
                (!experimental_menu.empty() && _wcsnicmp(item, menu_key, std::size(menu_key) - 1) == 0)) continue;
            entries.emplace_back(item);
        }
        if (!user_data_2011.empty()) entries.emplace_back(key + user_data_2011.wstring());
        if (!experimental_menu.empty()) entries.emplace_back(menu_key + experimental_menu.wstring());
        std::sort(entries.begin(), entries.end(), [](const auto& a, const auto& b) {
            return _wcsicmp(a.c_str(), b.c_str()) < 0;
        });
        for (const auto& entry : entries) environment.insert(environment.end(), entry.c_str(), entry.c_str() + entry.size() + 1);
        environment.push_back(0);
    }
    std::error_code fs_error;
    if (!std::filesystem::create_directories(log_directory, fs_error) && fs_error) {
        error = L"Falha ao criar a pasta da sessão.";
        return false;
    }
    log_directory_ = log_directory;
    start_tick_ = GetTickCount64();
    phase_ = "prepare";
    process_id_ = 0;
    start_time_ = std::filesystem::file_time_type::clock::now();
    crash_directory_.clear();
    if (_wcsicmp(executable.filename().c_str(), L"svr2011.exe") == 0)
        crash_directory_ = executable.parent_path() / L"UserData" / L"crashes";
    write_system_info(log_directory_);
    {
        std::ofstream metadata(log_directory_ / L"session.txt");
        metadata << "session=" << narrow(log_directory_.filename().wstring()) << '\n';
        metadata << "launcher_pid=" << GetCurrentProcessId() << '\n';
        metadata << "executable=" << narrow(executable.filename().wstring()) << '\n';
        std::error_code size_error;
        const auto size = std::filesystem::file_size(executable, size_error);
        if (!size_error) metadata << "executable_size=" << size << '\n';
        for (const auto& argument : arguments) {
            if (argument == L"--svr_graphics_api=d3d12" || argument == L"--svr_graphics_api=vulkan")
                metadata << "requested_" << narrow(argument.substr(2)) << '\n';
        }
    }
    if (!write_file(narrow((log_directory_ / L"args.txt").wstring()), narrow(command) + "\r\n")) {
        error = L"Falha ao registrar os parâmetros da sessão.";
        return false;
    }
    phase_ = "update_lock";
    const auto lock_path = std::filesystem::path(exe_dir_w()) / L"Collection.update.lock";
    update_lock_ = CreateFileW(lock_path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_ALWAYS,
                               FILE_ATTRIBUTE_NORMAL, nullptr);
    if (update_lock_ == INVALID_HANDLE_VALUE) {
        const auto code = GetLastError();
        error = L"Não foi possível reservar a sessão. Verifique se há uma atualização em andamento.";
        finish(code);
        return false;
    }
    const auto pending = lock_path.parent_path() / L".port-update" / L"pending";
    if (GetFileAttributesW(pending.c_str()) != INVALID_FILE_ATTRIBUTES) {
        error = L"Recupere a atualização dos ports antes de iniciar uma sessão.";
        finish(ERROR_BUSY);
        return false;
    }
    STARTUPINFOW startup = {};
    startup.cb = sizeof startup;
    PROCESS_INFORMATION info = {};
    phase_ = "job";
    job_ = CreateJobObjectW(nullptr, nullptr);
    if (!job_) {
        const DWORD code = GetLastError();
        error = L"Falha ao criar a supervisão da sessão. Erro do Windows " + std::to_wstring(code) + L".";
        finish(code);
        return false;
    }
    phase_ = "spawn";
    if (!CreateProcessW(executable.c_str(), command.data(), nullptr, nullptr, FALSE, CREATE_SUSPENDED | CREATE_UNICODE_ENVIRONMENT,
                        environment.empty() ? nullptr : environment.data(),
                        executable.parent_path().c_str(), &startup, &info)) {
        const DWORD code = GetLastError();
        error = L"Falha ao iniciar o programa. Erro do Windows " + std::to_wstring(code) + L".";
        finish(code);
        return false;
    }
    process_ = info.hProcess;
    process_id_ = info.dwProcessId;
    phase_ = "attach";
    if (!AssignProcessToJobObject(job_, process_) || ResumeThread(info.hThread) == static_cast<DWORD>(-1)) {
        const DWORD code = GetLastError();
        TerminateProcess(process_, code);
        CloseHandle(info.hThread);
        error = L"Falha ao supervisionar a sessão. Erro do Windows " + std::to_wstring(code) + L".";
        finish(code);
        return false;
    }
    CloseHandle(info.hThread);
    phase_ = "game";
    return true;
}

void Session::finish(DWORD exit_code)
{
    const auto elapsed = GetTickCount64() - start_tick_;
    if (process_ && exit_code != 0 && !crash_directory_.empty())
        collect_crashes(crash_directory_, log_directory_, start_time_);
    if (process_) CloseHandle(process_);
    process_ = nullptr;
    if (job_) CloseHandle(job_);
    job_ = nullptr;
    if (update_lock_ != INVALID_HANDLE_VALUE) CloseHandle(update_lock_);
    update_lock_ = INVALID_HANDLE_VALUE;
    std::ofstream log(log_directory_ / L"result.txt");
    log << "exit_code=" << exit_code << '\n';
    log << "elapsed_ms=" << elapsed << '\n';
    log << "phase=" << phase_ << '\n';
    if (process_id_) log << "process_pid=" << process_id_ << '\n';
}

bool Session::poll(DWORD& exit_code)
{
    if (!process_) return false;
    JOBOBJECT_BASIC_ACCOUNTING_INFORMATION accounting{};
    if (!QueryInformationJobObject(job_, JobObjectBasicAccountingInformation, &accounting, sizeof accounting, nullptr)) {
        phase_ = "supervision";
        exit_code = GetLastError();
    } else {
        if (accounting.ActiveProcesses > 0) return false;
        if (!GetExitCodeProcess(process_, &exit_code)) exit_code = GetLastError();
    }
    finish(exit_code);
    return true;
}

DWORD Session::wait()
{
    DWORD code = ERROR_INVALID_HANDLE;
    if (process_) {
        WaitForSingleObject(process_, INFINITE);
        while (!poll(code)) Sleep(50);
    }
    return code;
}
