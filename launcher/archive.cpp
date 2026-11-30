// Backup selection and transactional ZIP publication adapted from COGBox
// Gears2-Native/cogbox/src/main.cpp (MIT, copyright 2026 Shagg).
#include "archive.h"
#include "cogbox/miniz/miniz.h"
#include "cogbox/util.h"

#include <cstdio>
#include <memory>
#include <set>
#include <vector>
#include <windows.h>

namespace fs = std::filesystem;
namespace {
using Entry = std::pair<fs::path, std::string>;
using File = std::unique_ptr<FILE, decltype(&fclose)>;

bool plain(const fs::path& path)
{
    const auto attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        const auto error = GetLastError();
        if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND)
            throw fs::filesystem_error("GetFileAttributesW", path, std::error_code(error, std::system_category()));
        return false;
    }
    return !(attrs & FILE_ATTRIBUTE_REPARSE_POINT);
}

bool excluded(const std::wstring& name)
{
    return _wcsicmp(name.c_str(), L"00000002") == 0 || _wcsicmp(name.c_str(), L"000B0000") == 0 ||
           _wcsicmp(name.c_str(), L"cache") == 0 || _wcsicmp(name.c_str(), L"crashes") == 0;
}

bool safe_component(const std::wstring& name)
{
    if (name.empty() || name.back() == L' ' || name.back() == L'.' ||
        name.find_first_of(L"<>:\"\\|?*") != std::wstring::npos ||
        name.find_first_of(L'/') != std::wstring::npos) return false;
    for (wchar_t c : name) if (c < 32) return false;
    auto device = name.substr(0, name.find(L'.'));
    while (!device.empty() && device.back() == L' ') device.pop_back();
    for (const auto* reserved : {L"CON", L"PRN", L"AUX", L"NUL", L"CONIN$", L"CONOUT$"}) {
        if (_wcsicmp(device.c_str(), reserved) == 0) return false;
    }
    return device.size() != 4 ||
           (_wcsnicmp(device.c_str(), L"COM", 3) != 0 && _wcsnicmp(device.c_str(), L"LPT", 3) != 0) ||
           std::wstring_view(L"0123456789¹²³").find(device.back()) == std::wstring_view::npos;
}

bool save_root(int year, const std::wstring& name)
{
    if (year == 2011) return _wcsicmp(name.c_str(), L"Saves") == 0 || _wcsicmp(name.c_str(), L"UserData") == 0;
    return _wcsicmp(name.c_str(), L"userdata") == 0 ||
           (year == 2009 && _wcsicmp(name.c_str(), L"userdata-mods") == 0);
}

std::wstring zip(const std::vector<Entry>& entries, const fs::path& output)
{
    if (entries.empty()) return L"Nenhum arquivo para incluir.";
    fs::create_directories(output.parent_path());
    auto partial = output;
    partial += L".partial";
    File file(_wfopen(partial.c_str(), L"wbx"), fclose);
    if (!file) return L"Falha ao criar o arquivo temporário.";
    mz_zip_archive archive{};
    bool ok = mz_zip_writer_init_cfile(&archive, file.get(), 0);
    if (ok) {
        for (const auto& [path, name] : entries) {
            File source(_wfopen(path.c_str(), L"rb"), fclose);
            if (!source || _fseeki64(source.get(), 0, SEEK_END) != 0) {
                ok = false;
                break;
            }
            const auto size = _ftelli64(source.get());
            ok = size >= 0 && _fseeki64(source.get(), 0, SEEK_SET) == 0 &&
                (size == 0 ? mz_zip_writer_add_mem(&archive, name.c_str(), nullptr, 0, 0) :
                 mz_zip_writer_add_cfile(&archive, name.c_str(), source.get(), size, nullptr, nullptr, 0,
                                        MZ_DEFAULT_LEVEL, nullptr, 0, nullptr, 0));
            if (!ok) break;
        }
        ok = (ok && mz_zip_writer_finalize_archive(&archive));
        if (!mz_zip_writer_end(&archive)) ok = false;
    }
    if (fclose(file.release()) != 0) ok = false;
    if (ok && MoveFileExW(partial.c_str(), output.c_str(), MOVEFILE_WRITE_THROUGH)) return {};
    DeleteFileW(partial.c_str());
    return L"Falha ao gravar ou publicar o ZIP.";
}
}

std::wstring backup_saves(int year, const fs::path& port, const fs::path& output, bool profile)
{
    std::vector<Entry> entries;
    const std::vector<fs::path> roots = year == 2011 ? std::vector<fs::path>{L"Saves", L"UserData"} :
        year == 2009 ? std::vector<fs::path>{L"userdata", L"userdata-mods"} : std::vector<fs::path>{L"userdata"};
    for (const auto& folder : roots) {
        const auto base = year == 2011 && profile && folder == L"Saves" ? port / L"UserData" / folder : port / folder;
        if (!plain(base)) continue;
        for (fs::recursive_directory_iterator entry(base), end; entry != end; ++entry) {
            const auto& path = entry->path();
            const auto name = path.filename().wstring();
            if (!plain(path) || excluded(name) ||
                (year == 2011 && profile && folder == L"UserData" && path == base / L"Saves")) {
                entry.disable_recursion_pending();
                continue;
            }
            if (entry->is_regular_file()) {
                entries.emplace_back(path, narrow((folder / path.lexically_relative(base)).generic_wstring()));
            }
        }
    }
    return zip(entries, output);
}

std::wstring restore_saves(int year, const fs::path& source, const fs::path& destination)
{
    File input(_wfopen(source.c_str(), L"rb"), fclose);
    mz_zip_archive archive{};
    if (!input || !mz_zip_reader_init_cfile(&archive, input.get(), 0, 0)) return L"ZIP de saves inválido.";
    const auto end = [](mz_zip_archive* reader) { mz_zip_reader_end(reader); };
    std::unique_ptr<mz_zip_archive, decltype(end)> reader(&archive, end);
    fs::create_directories(destination.parent_path());
    auto staging = destination;
    staging += L".partial-" + std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(GetTickCount64());
    if (!fs::create_directory(staging)) return L"Não foi possível reservar o diretório de restauração.";
    const auto clean = [](const fs::path* path) { std::error_code error; fs::remove_all(*path, error); };
    std::unique_ptr<const fs::path, decltype(clean)> cleanup(&staging, clean);
    unsigned files = 0;
    uint64_t total = 0;
    for (mz_uint i = 0; i < mz_zip_reader_get_num_files(&archive); ++i) {
        mz_zip_archive_file_stat stat{};
        const auto length = mz_zip_reader_get_filename(&archive, i, nullptr, 0);
        if (!length || length > 4096 || !mz_zip_reader_file_stat(&archive, i, &stat) || !stat.m_is_supported)
            return L"Entrada de ZIP inválida.";
        std::string name(length, '\0');
        mz_zip_reader_get_filename(&archive, i, name.data(), length);
        name.pop_back();
        const auto wide = widen(name);
        if (narrow(wide) != name || name.find('\0') != std::string::npos || name.find('\\') != std::string::npos)
            return L"Nome de arquivo inválido no backup.";
        const fs::path path(wide);
        if (path.empty() || path.has_root_path() || !save_root(year, path.begin()->wstring()))
            return L"O ZIP não contém a estrutura de saves esperada para o título.";
        fs::path relative;
        for (const auto& part : path) {
            if (part.empty() && stat.m_is_directory) continue;
            if (!safe_component(part.wstring()) || excluded(part.wstring())) return L"Caminho recusado no backup.";
            relative /= part;
        }
        if (stat.m_is_directory) continue;
        if (!path.has_parent_path() || stat.m_uncomp_size > (8ull << 30) - total ||
            ((stat.m_external_attr >> 16) & 0170000) == 0120000)
            return L"Entrada de save não suportada.";
        total += stat.m_uncomp_size;
        if (year == 2011 && _wcsicmp(path.begin()->c_str(), L"Saves") == 0) relative = L"UserData" / relative;
        const auto target = staging / relative;
        fs::create_directories(target.parent_path());
        File output(_wfopen(target.c_str(), L"wbx"), fclose);
        if (!output || !mz_zip_reader_extract_to_cfile(&archive, i, output.get(), 0) ||
            fclose(output.release()) != 0) return L"Falha ao restaurar o save ou entrada duplicada.";
        ++files;
    }
    if (!files) return L"O ZIP não contém saves.";
    if (!MoveFileExW(staging.c_str(), destination.c_str(), MOVEFILE_WRITE_THROUGH))
        return L"O perfil já tem dados para este título, ou o destino está indisponível.";
    cleanup.release();
    return {};
}

std::wstring export_session(const fs::path& logs, const fs::path& output, bool include_dumps)
{
    fs::path latest;
    fs::file_time_type last_write{};
    if (plain(logs)) {
        for (const auto& entry : fs::directory_iterator(logs)) {
            const auto result = entry.path() / L"result.txt";
            if (!plain(entry.path()) || !entry.is_directory() || !plain(result) ||
                !fs::is_regular_file(result)) continue;
            const auto modified = fs::last_write_time(result);
            if (latest.empty() || modified > last_write || (modified == last_write && entry.path() > latest)) {
                latest = entry.path();
                last_write = modified;
            }
        }
    }
    if (latest.empty()) return L"Nenhuma sessão encerrada.";
    std::vector<Entry> entries;
    for (const auto* name : {"args.txt", "game.log", "result.txt", "system.txt", "session.txt"}) {
        const auto path = latest / name;
        if (plain(path) && fs::is_regular_file(path)) entries.emplace_back(path, name);
    }
    for (const auto& entry : fs::directory_iterator(latest)) {
        const auto name = entry.path().filename().wstring();
        const auto extension = entry.path().extension();
        if (name.compare(0, 6, L"crash_") == 0 && (extension == L".txt" || (include_dumps && extension == L".dmp")) &&
            plain(entry.path()) && entry.is_regular_file()) entries.emplace_back(entry.path(), narrow(name));
    }
    return zip(entries, output);
}
