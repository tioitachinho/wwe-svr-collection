// COGBox - the games (see games.h)
#include "games.h"
#include "collection_media.h"
#include <optional>
#include <cwctype>
#include <algorithm>
#include "x360fs.h"

#include <windows.h>
#include <winioctl.h>
#include <cstdio>
#include <cstring>
#include <vector>

// SvR catalog for the original COGBox carousel. Media validation belongs to the Collection launcher.
static const GameDef k_games[G_ALL] = {
    { G_GEARS2, "WWE SmackDown vs. Raw 2008", "SvR 2008", "2008", "ports/2008", 0x5451080Bu, "svr2008.exe", "game.log",
      "", false, "", "", {}, {}, "2008", "Adicione sua mídia para jogar", "", "" },
    { G_GEARS3, "WWE SmackDown vs. Raw 2009", "SvR 2009", "2009", "ports/2009", 0x54510826u, "svr2009.exe", "game.log",
      "", false, "", "", {}, {}, "2009", "Adicione sua mídia para jogar", "", "" },
    { G_JUDGMENT, "WWE SmackDown vs. Raw 2010", "SvR 2010", "2010", "ports/2010", 0x54510844u, "svr2010.exe", "game.log",
      "", false, "", "", {}, {}, "2010", "Adicione sua mídia para jogar", "", "" },
    { G_GEARS1, "WWE SmackDown vs. Raw 2011", "SvR 2011", "2011", "ports/2011", 0x5451085Du, "svr2011.exe", "game.log",
      "", false, "", "", {}, {}, "2011", "Adicione sua mídia para jogar", "", "" },
    { G_SVR2007, "WWE SmackDown vs. Raw 2007", "SvR 2007", "2007", "ports/2007", 0x545107E0u, "svr2007.exe", "game.log",
      "", false, "", "", {}, {}, "2007", "Adicione sua mídia para jogar", "", "" },
};

static const int k_slotGame[G_ALL] = { G_SVR2007, G_GEARS2, G_GEARS3, G_JUDGMENT, G_GEARS1 };
int game_at_slot(int slot) { return k_slotGame[((slot % G_ALL) + G_ALL) % G_ALL]; }

const GameDef &game_def(int g) { return k_games[g < 0 || g >= G_ALL ? 0 : g]; }

// 0.6.1 (Shagg): region copies that carry their own title ID. The Japanese Gears of War 2 disc is 4D5308C8
// (the US disc is 4D53082D); Shagg checked the disc and called it compatible.
struct RegionTitle { GameId game; uint32_t titleId; };
static const std::vector<RegionTitle> k_regionTitles;
int game_by_title_id(uint32_t tid)
{
    for (int g = 0; g < G_COUNT; g++)
        if (k_games[g].titleId == tid) return g;
    for (const RegionTitle &r : k_regionTitles)
        for (int g = 0; g < G_COUNT; g++)
            if (k_games[g].id == r.game && r.titleId == tid) return g;
    return -1;
}

std::vector<uint32_t> region_title_ids(int g)
{
    std::vector<uint32_t> out;
    for (const RegionTitle &r : k_regionTitles)
        if (k_games[g < 0 || g >= G_ALL ? 0 : g].id == r.game) out.push_back(r.titleId);
    return out;
}

std::string game_root(int g) { return join(exe_dir(), game_def(g).dir); }
// 0.5.0 (Shagg): profiles - profile 1 keeps <game>\user (every save from before); profile N >= 2 gets <game>\user-pN.
// Downloaded content (0000000000000000, machine-wide on the console) is shared: profile_link_content() joins it.
static int g_profile = 1;
void set_current_profile(int id) { g_profile = id < 1 ? 1 : id; }
int current_profile() { return g_profile; }
std::string game_user_dir_for(int g, int profile) { return join(game_root(g), profile <= 1 ? std::string("user") : "user-p" + std::to_string(profile)); }
std::string game_user_dir(int g) { return game_user_dir_for(g, g_profile); }
std::string game_content_dir(int g) { return join(game_user_dir_for(g, 1), "0000000000000000"); }   // DLC: always profile 1's
void profile_link_content(int g)
{
    if (g_profile <= 1) return;
    const std::string shared = game_content_dir(g), mine = join(game_user_dir(g), "0000000000000000");
    make_dirs(shared);
    make_dirs(game_user_dir(g));
    if (GetFileAttributesW(widen(mine).c_str()) != INVALID_FILE_ATTRIBUTES) return;   // there (a link, or the player's own)
    // a directory junction (no administrator rights needed) so this profile sees the same downloaded content.
    // 0.5.0 review: made directly (FSCTL_SET_REPARSE_POINT), not through "cmd /c mklink /J" - cmd expanded %...% and ^
    // in folder names and the launcher waited for it on the window thread.
    std::wstring target = widen(shared);
    if (target.rfind(L"\\\\?\\", 0) == 0) target = target.substr(4);   // a \\?\ long path: the bare path
    target = L"\\??\\" + target;                                        // NT form, as mklink /J writes it
    if (!CreateDirectoryW(widen(mine).c_str(), nullptr)) return;
    HANDLE h = CreateFileW(widen(mine).c_str(), GENERIC_WRITE, 0, nullptr, OPEN_EXISTING,
                           FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    bool ok = false;
    if (h != INVALID_HANDLE_VALUE) {
        const std::wstring print = widen(shared);
        const USHORT subLen = USHORT(target.size() * sizeof(wchar_t)), prLen = USHORT(print.size() * sizeof(wchar_t));
        std::vector<BYTE> buf(8 + 8 + subLen + 2 + prLen + 2, 0);
        auto put16 = [&](size_t at, USHORT v) { memcpy(&buf[at], &v, 2); };
        const DWORD tag = IO_REPARSE_TAG_MOUNT_POINT;
        memcpy(&buf[0], &tag, 4);
        put16(4, USHORT(buf.size() - 8));                 // ReparseDataLength
        put16(8, 0); put16(10, subLen);                   // SubstituteName offset / length
        put16(12, USHORT(subLen + 2)); put16(14, prLen);  // PrintName offset / length
        memcpy(&buf[16], target.data(), subLen);
        memcpy(&buf[16 + subLen + 2], print.data(), prLen);
        DWORD got = 0;
        ok = DeviceIoControl(h, FSCTL_SET_REPARSE_POINT, buf.data(), DWORD(buf.size()), nullptr, 0, &got, nullptr) != 0;
        CloseHandle(h);
    }
    if (!ok) RemoveDirectoryW(widen(mine).c_str());   // the empty folder we just made (never a folder with content)
}
std::string game_logs_dir(int g) { return join(game_root(g), "logs"); }
std::string game_shader_dir(int g) { return join(game_root(g), "shadercache"); }
std::string game_default_data_dir(int g) { return join(game_root(g), "game\\extracted"); }
std::string game_default_update_dir(int g) { return join(game_root(g), "game\\update"); }

static int64_t file_time(const std::string &p)
{
    WIN32_FILE_ATTRIBUTE_DATA d;
    if (!GetFileAttributesExW(widen(p).c_str(), GetFileExInfoStandard, &d)) return 0;
    return (int64_t)(((uint64_t)d.ftLastWriteTime.dwHighDateTime << 32) | d.ftLastWriteTime.dwLowDateTime);
}

std::string cached_sha1(Ini &ini, const std::string &path)
{
    uint64_t size = file_size(path);
    int64_t t = file_time(path);
    char tag[64];
    snprintf(tag, sizeof tag, "%llu:%lld:", (unsigned long long)size, (long long)t);
    std::string have = ini.get("Hashes", path);
    if (have.size() > 40 && have.compare(0, strlen(tag), tag) == 0) return have.substr(strlen(tag));
    std::string h = x360fs::sha1_file(widen(path));
    if (!h.empty()) ini.set("Hashes", path, tag + h);
    return h;
}

// Job 647: the program's own fingerprint (the XEX after its header), cached like cached_sha1
std::string cached_code_sha1(Ini &ini, const std::string &path)
{
    uint64_t size = file_size(path);
    int64_t t = file_time(path);
    char tag[64];
    snprintf(tag, sizeof tag, "%llu:%lld:", (unsigned long long)size, (long long)t);
    std::string have = ini.get("CodeHashes", path);
    if (have.size() > 40 && have.compare(0, strlen(tag), tag) == 0) return have.substr(strlen(tag));
    std::string h = x360fs::xex_code_sha1(widen(path));
    if (!h.empty()) ini.set("CodeHashes", path, tag + h);
    return h;
}

static bool fp_match(const Fingerprint &f, const std::string &full, const std::string &code)
{
    return (!full.empty() && full == f.sha1) || (!code.empty() && *f.code && code == f.code);
}
// Game programs (default.xex) players have reported working, beyond the one each port is made for.
struct ReportedXex { GameId game; const char *sha1; };
static const ReportedXex k_reportedXex[] = {
    { G_GEARS1, "c25a48e7cd98fc61aa4369b614dce782c4cb2152" },   // #127, 13,086,720 bytes (COGBox 0.3.7)
    { G_GEARS1, "5ed6f2a3746bfe02a994a226a10cdacca142030f" },   // #88, 3,252,224 bytes (COGBox 0.3.0)
    { G_JUDGMENT, "04f61832c48746df328e93bbeae40e20f72ce721" },   // #189 / #190, 23,150,592 bytes (COGBox 0.4.5)
    { G_GEARS2, "2f94977d2d2d7d1df4ed1932d350e61dd9e6251f" },     // Japan disc (4D5308C8), 18,825,216 bytes (0.6.1, Shagg)
    { G_JUDGMENT, "b9cc2b850b43f6e385404e3f7c19b167d228c058" },   // Japan disc (En/Ja/Pt), 22,855,680 bytes (0.6.1, Shagg)
};
bool xex_is_tested(const GameDef &d, const std::string &full, const std::string &code)
{
    if (fp_match(d.xex, full, code)) return true;
    for (const ReportedXex &r : k_reportedXex) if (r.game == d.id && !full.empty() && full == r.sha1) return true;
    return false;
}
// Job 648 (Shagg 23:23): a region disc's title update - the same patch after its header counts as the tested one
// Title updates players have reported working, beyond the one each port is made for (GitHub #51, LeffetheProgrammer:
// a Gears 2 Title Update 6 of the same size with a different file - probably another region's copy).
struct ReportedXexp { GameId game; const char *sha1; };
static const ReportedXexp k_reportedXexp[] = {
    { G_GEARS2, "acfe0507c5a196eb322b36e91b4ca44233d40da5" },   // #51, 2,074,624 bytes
    { G_GEARS3, "12cbb408bf77f1fa0ab69e5eb01d5028ce4b2bbf" },   // #56, Title Update 6, 1,908,736 bytes
    { G_JUDGMENT, "d7c0b9ede168544b9a24d6e5afe3992cd87022ca" }, // #57, Title Update 4, 1,888,256 bytes
    { G_JUDGMENT, "d7cd928cded5fe3798377b0c26a9591298144f60" }, // #61, Title Update 4, 1,888,256 bytes
    { G_GEARS3, "20030da09581f4374f2f6820ff9fbf31a35dfffe" },   // #64, Title Update 6, 1,908,736 bytes
    // GitHub #138: #66 and #84 (Gears 3, 1,513,472 bytes) were reported on 0.2.5 / 0.3.0, when the disc build ran
    // without the update. They are not Title Update 6 (1,908,736 bytes): the patch makes version 0.0.1.11, so the
    // TU6-only port (0.4.0+) finds no code at the entry point and Windows ends it (0xC0000374). No longer "tested".
    // { G_GEARS3, "2b5866d2db5401f266de617679dba5cfd848096e" },   // #66, 1,513,472 bytes
    { G_JUDGMENT, "75a392f838611700ba8ddc679ad4152f65e851b0" }, // #69, Title Update 4, 1,888,256 bytes
    { G_JUDGMENT, "730af13877e29b78491fa3df5e07878ffd0426c0" }, // #70, Title Update 4, 1,888,256 bytes
    // { G_GEARS3, "d05adc22bff6197229fc3685558ba5bed6b30abf" },   // #84, 1,513,472 bytes (#138)
    { G_GEARS3, "b2a6e5308155650448b27b74e169101596abc98d" },   // #86, Title Update 6, 1,908,736 bytes
    { G_GEARS3, "67b0c9c5fcd8ed15bcc79eb62e273d75e6e1ece6" },   // #109, Title Update 6, 1,908,736 bytes (COGBox 0.3.5)
    { G_GEARS3, "0260fc74ce836518c9e29f24b36b0e96de30c5c9" },   // #230, Title Update 6, 1,908,736 bytes (COGBox 0.4.7)
};
bool xexp_is_tested(const GameDef &d, const std::string &full, const std::string &code)
{
    if (fp_match(d.xexp, full, code)) return true;
    for (const ReportedXexp &r : k_reportedXexp) if (r.game == d.id && !full.empty() && full == r.sha1) return true;
    return false;
}

int reported_working_count(int g, bool update)
{
    int n = 0;
    if (update) { for (const ReportedXexp &r : k_reportedXexp) if (r.game == game_def(g).id) ++n; }
    else { for (const ReportedXex &r : k_reportedXex) if (r.game == game_def(g).id) ++n; }
    return n;
}
std::string tested_update_text(int g)
{
    const GameDef &d = game_def(g);
    return std::string(d.updateName) + " (version " + d.updateVersion + ")";
}
std::string tested_disc_text(int g) { return std::string("the disc (version ") + game_def(g).discVersion + ")"; }

void game_set_data(Ini &ini, int g, const std::string &dataDir, bool own)
{
    const GameDef &d = game_def(g);
    if (dataDir.empty()) ini.remove(d.key, "GameFolder"); else ini.set(d.key, "GameFolder", dataDir);
    ini.seti(d.key, "OwnFolder", own ? 1 : 0);
}

void game_set_update(Ini &ini, int g, const std::string &updateDir)
{
    const GameDef &d = game_def(g);
    if (updateDir.empty()) ini.remove(d.key, "UpdateFolder"); else ini.set(d.key, "UpdateFolder", updateDir);
}

// Match the r6 media discovery order. Launch still verifies the selected revision.
static std::string discover_collection_media(const std::string &port, const GameDef &game)
{
    namespace fs = std::filesystem;
    const auto base = fs::path(widen(port));
    const int year = std::stoi(game.key);
    const auto valid = [year](const fs::path &path) {
        return static_cast<bool>(collection_media::Inspect(path, year));
    };
    for (const auto &folder : {base / L"assets", base}) {
        if (file_exists((folder / L"default.xex").u8string()) && valid(folder))
            return folder.u8string();
    }
    const auto isImage = [](const fs::path &path) {
        auto ext = path.extension().wstring();
        std::transform(ext.begin(), ext.end(), ext.begin(), [](wchar_t ch) { return std::towlower(ch); });
        return ext == L".iso" || ext == L".xiso";
    };
    std::error_code ec;
    std::optional<fs::path> image;
    for (fs::directory_iterator entry(base, ec), end; !ec && entry != end; entry.increment(ec)) {
        const auto &path = entry->path();
        if (!isImage(path) || !valid(path)) continue;
        if (image) { image.reset(); break; }
        image = path;
    }
    if (image) return image->u8string();

    std::string remembered;
    if (!read_file(join(port, "svr" + std::string(game.key) + "-game.txt"), remembered, 32768)) return {};
    const auto newline = remembered.find_first_of("\r\n");
    if (newline != std::string::npos) remembered.resize(newline);
    const auto last = remembered.find_last_not_of(' ');
    if (last == std::string::npos) return {};
    remembered.resize(last + 1);
    auto path = fs::path(widen(remembered));
    if (path.is_relative()) path = base / path;
    if ((isImage(path) || file_exists((path / L"default.xex").u8string())) && valid(path))
        return path.u8string();
    return {};
}

// ETAPA 4.3: a pasta da colecao mudou de lugar (ou de letra de unidade). Um caminho cadastrado que nao existe mais e que
// ficava dentro da colecao (a extracao do 2011 em ports/2011, uma ISO guardada numa subpasta) e procurado na pasta atual
// pelas suas ultimas partes (pelo menos pasta e nome); o mais longo que existir vale. Vazio quando nao acha.
static std::string relocate_in_collection(const std::string &path)
{
    std::vector<std::string> parts;
    std::string cur;
    for (char c : path) { if (c == '\\' || c == '/') { if (!cur.empty()) parts.push_back(cur); cur.clear(); } else cur += c; }
    if (!cur.empty()) parts.push_back(cur);
    const size_t n = parts.size();
    for (size_t k = std::min<size_t>(5, n > 1 ? n - 1 : 0); k >= 2; k--) {
        std::string candidate = exe_dir();
        for (size_t i = n - k; i < n; i++) candidate = join(candidate, parts[i]);
        if (file_exists(candidate) || dir_exists(candidate)) return candidate;
    }
    return {};
}

void game_refresh(int g, Ini &, GameState &st, bool)
{
    const GameDef &d = game_def(g);
    Ini collection;
    collection.load(join(exe_dir(), "Collection.ini"));
    st = GameState{};
    for (const char *key : { "Media", "PortFolder" }) {   // (Collection.exe le o mesmo arquivo: corrigido para os dois)
        const std::string was = collection.get(d.key, key);
        if (was.empty() || file_exists(was) || dir_exists(was)) continue;
        const std::string now = relocate_in_collection(was);
        if (now.empty()) continue;
        collection.set(d.key, key, now);
        collection.save();
    }
    const auto media = collection.get(d.key, "Media");
    std::string port = collection.get(d.key, "PortFolder");
    if (port.empty() && g == G_GEARS1 && dir_exists(media) && file_exists(join(media, d.exeName)))
        port = media;
    if (port.empty()) port = game_root(g);
    st.portExeDisc = join(port, d.exeName);
    if (!file_exists(st.portExeDisc)) {
        st.portExeDisc.clear();
        st.ready = R_NO_PORT;
        return;
    }
    if (g == G_GEARS1) {
        if (file_exists(join(port, "default.xex"))) st.dataDir = port;
    } else {
        st.dataDir = media.empty() ? discover_collection_media(port, d) : media;
    }
    st.ready = st.dataDir.empty() ? R_NO_COPY :
        (file_exists(st.dataDir) || dir_exists(st.dataDir) ? R_READY : R_COPY_MISSING);
}
