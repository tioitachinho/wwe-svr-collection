#pragma once

#include <filesystem>
#include <string>
#include <vector>
#include <windows.h>

struct Session {
    Session() = default;
    ~Session();
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;

    bool start(const std::filesystem::path& executable, const std::vector<std::wstring>& arguments,
               const std::filesystem::path& log_directory, std::wstring& error,
               const std::filesystem::path& user_data_2011 = {},
               const std::filesystem::path& experimental_menu = {});
    bool poll(DWORD& exit_code);
    DWORD wait();
    explicit operator bool() const { return process_ != nullptr; }
    const std::filesystem::path& log_directory() const { return log_directory_; }

private:
    void finish(DWORD exit_code);
    HANDLE process_ = nullptr;
    HANDLE job_ = nullptr;
    HANDLE update_lock_ = INVALID_HANDLE_VALUE;
    const char* phase_ = "prepare";
    DWORD process_id_ = 0;
    ULONGLONG start_tick_ = 0;
    std::filesystem::file_time_type start_time_;
    std::filesystem::path crash_directory_;
    std::filesystem::path log_directory_;
};
