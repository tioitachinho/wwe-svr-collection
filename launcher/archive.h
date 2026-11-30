#pragma once

#include <filesystem>
#include <string>

std::wstring backup_saves(int year, const std::filesystem::path& port, const std::filesystem::path& output,
                          bool profile = false);
std::wstring restore_saves(int year, const std::filesystem::path& source, const std::filesystem::path& destination);
std::wstring export_session(const std::filesystem::path& logs, const std::filesystem::path& output,
                            bool include_dumps = false);
