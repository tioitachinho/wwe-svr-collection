// COGBox - starting a game, waiting for it, and saying in plain words what happened when it ends badly; the problem
// report. The exit-code meanings and the report's contents follow Gears2-Native's launcher (tools\launcher.ps1,
// patch 0131).
#include "app.h"
#include <string_view>
#include "report.h"
#include "theme.h"
#include "i18n.h"
#include "x360fs.h"
#include "crash_dump.h"
#include "social_model.h"   // kPreferLobbyPrefix (0.6.4)
#include "mod_conflicts.h"   // the mods' folders listed again when a game closes
#include "crash_hints.h"   // GitHub #456: out of memory read from the log

#include <windows.h>
#include <shobjidl.h>   // 0.1.1: ITaskbarList2::MarkFullscreenWindow (the overlay hides the taskbar)
#include <cstdio>
#include <cstring>
#include <algorithm>

static std::string hex32(DWORD c) { char b[16]; snprintf(b, sizeof b, "0x%08lX", (unsigned long)c); return b; }

static const char *exit_meaning(DWORD code)
{
    switch (code) {
    case 0xC0000005: return "it crashed (a memory access error, 0xC0000005)";
    case 0xC0000409: return "it stopped itself after a fatal error (0xC0000409)";
    case 0xC0000374: return "its memory got corrupted (0xC0000374)";
    case 0xC000001D: return "this CPU lacks an instruction the build needs (0xC000001D) - the ports are built for CPUs with AVX2 (2013 and newer)";
    case 0xC0000135: return "a file it needs next to it is missing (0xC0000135) - unzip the COGBox release again, keeping every file";
    case 0xC0000139: return "the game's exe and a DLL next to it are from different COGBox versions (0xC0000139) - unzip the COGBox release again over the old files, keeping every file";   // GitHub #382
    case 0xC0000142: return "a DLL it needs failed to start (0xC0000142)";
    case 0xC0000017: return "Windows ran out of memory for it (0xC0000017)";   // GitHub #456: STATUS_NO_MEMORY
    case 0xC000012D: return "Windows ran out of memory for it - the page file is full or too small (0xC000012D)";   // STATUS_COMMITMENT_LIMIT
    case 0x887A0005: return "the graphics card stopped responding or its driver was reset (0x887A0005)";
    case 0x887A0006: return "the graphics card stopped responding (0x887A0006)";
    case 0x887A0007: return "the graphics driver was reset (0x887A0007)";
    case 1: return "it ended with an error, or was ended from outside (Task Manager)";
    case 0xE0C0B009: return "its renderer couldn't start (the game said why) - try the other Graphics API (Vulkan / DirectX 12) on the Graphics tab, and update Windows and the graphics driver";   // 0.2.0 (#9)
    }
    return nullptr;
}

// GitHub #194: 0xC0000135 (STATUS_DLL_NOT_FOUND) doesn't say which DLL. The exe's import table does: each DLL it
// names is looked for where Windows looks (the exe's folder, COGBox's shared folder that goes first on the game's PATH,
// System32, Windows, PATH), and the imports of the DLLs found outside Windows (ours, the runtime's) are checked too.
// The file is mapped, not read, so only the header and import pages are touched. Delay-loaded DLLs don't stop a start
// and are left out; api-ms-win-* / ext-ms-* names are API sets Windows resolves itself.
// GitHub #382: with `syms`, also each DLL's functions imported by name (ordinal imports are left out).
typedef std::vector<std::pair<std::string, std::vector<std::string>>> ImportSyms;
static std::vector<std::string> pe_imports(const std::string &path, ImportSyms *syms = nullptr)
{
    std::vector<std::string> out;
    HANDLE f = CreateFileW(widen(path).c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return out;
    LARGE_INTEGER sz = {};
    HANDLE m = GetFileSizeEx(f, &sz) && sz.QuadPart >= 4096 ? CreateFileMappingW(f, nullptr, PAGE_READONLY, 0, 0, nullptr) : nullptr;
    const uint8_t *b = m ? (const uint8_t *)MapViewOfFile(m, FILE_MAP_READ, 0, 0, 0) : nullptr;
    const uint64_t n = (uint64_t)sz.QuadPart;
    if (b) {
        {   // every read below is checked against the file's size: a damaged file gives no names, not a crash
            const IMAGE_DOS_HEADER *dos = (const IMAGE_DOS_HEADER *)b;
            const uint64_t pe = dos->e_magic == IMAGE_DOS_SIGNATURE ? (uint32_t)dos->e_lfanew : n;
            if (pe + sizeof(IMAGE_NT_HEADERS64) <= n && *(const DWORD *)(b + pe) == IMAGE_NT_SIGNATURE) {
                const IMAGE_FILE_HEADER *fh = (const IMAGE_FILE_HEADER *)(b + pe + 4);
                const uint8_t *opt = b + pe + 4 + sizeof(IMAGE_FILE_HEADER);
                const WORD magic = *(const WORD *)opt;
                const IMAGE_DATA_DIRECTORY *dd = nullptr;
                DWORD ndd = 0;
                if (magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC) {
                    const IMAGE_OPTIONAL_HEADER64 *o = (const IMAGE_OPTIONAL_HEADER64 *)opt; dd = o->DataDirectory; ndd = o->NumberOfRvaAndSizes;
                } else if (magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
                    const IMAGE_OPTIONAL_HEADER32 *o = (const IMAGE_OPTIONAL_HEADER32 *)opt; dd = o->DataDirectory; ndd = o->NumberOfRvaAndSizes;
                }
                const IMAGE_SECTION_HEADER *sec = (const IMAGE_SECTION_HEADER *)(opt + fh->SizeOfOptionalHeader);
                const uint64_t secEnd = (uint64_t)((const uint8_t *)(sec + fh->NumberOfSections) - b);
                auto off = [&](DWORD rva) -> uint64_t {   // file offset of an RVA, n when it's in no section
                    for (WORD i = 0; i < fh->NumberOfSections; i++) {
                        const DWORD va = sec[i].VirtualAddress, len = std::max(sec[i].Misc.VirtualSize, sec[i].SizeOfRawData);
                        if (rva >= va && rva - va < len) {
                            const uint64_t o = (uint64_t)sec[i].PointerToRawData + (rva - va);
                            return o < n ? o : n;
                        }
                    }
                    return n;
                };
                if (dd && ndd > IMAGE_DIRECTORY_ENTRY_IMPORT && secEnd <= n && dd[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress) {
                    uint64_t at = off(dd[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);
                    for (int k = 0; k < 512 && at + sizeof(IMAGE_IMPORT_DESCRIPTOR) <= n; k++, at += sizeof(IMAGE_IMPORT_DESCRIPTOR)) {
                        const IMAGE_IMPORT_DESCRIPTOR *d = (const IMAGE_IMPORT_DESCRIPTOR *)(b + at);
                        if (!d->Name) break;
                        const uint64_t s = off(d->Name);
                        std::string name;
                        for (uint64_t i = s; i < n && i < s + 260 && b[i]; i++) name += (char)b[i];
                        if (!name.empty()) out.push_back(name);
                        if (syms && !name.empty()) {
                            std::vector<std::string> fns;
                            const bool is64 = magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC;
                            const uint64_t step = is64 ? 8 : 4;
                            uint64_t th = off(d->OriginalFirstThunk ? d->OriginalFirstThunk : d->FirstThunk);
                            for (int j = 0; j < 20000 && th + step <= n; j++, th += step) {
                                const uint64_t v = is64 ? *(const uint64_t *)(b + th) : *(const uint32_t *)(b + th);
                                if (!v) break;
                                if (v >> (is64 ? 63 : 31)) continue;   // by ordinal
                                const uint64_t ns = off((DWORD)v);
                                std::string fn;
                                for (uint64_t i = ns + 2; ns < n && i < n && i < ns + 2 + 512 && b[i]; i++) fn += (char)b[i];
                                if (!fn.empty()) fns.push_back(fn);
                            }
                            syms->push_back({ name, fns });
                        }
                    }
                }
            }
        }
        UnmapViewOfFile(b);
    }
    if (m) CloseHandle(m);
    CloseHandle(f);
    return out;
}

static std::string lower_ascii(std::string s) { for (char &c : s) if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a'); return s; }

// The folders Windows looks in for the game's DLLs, in its order; [0] is the exe's own folder.
static std::vector<std::string> dll_dirs(const std::string &exe)
{
    std::vector<std::string> v = { exe.substr(0, exe.find_last_of("\\/")) };
    const std::string shared = join(exe_dir(), "shared");
    if (dir_exists(shared)) v.push_back(shared);
    wchar_t w[MAX_PATH];
    UINT k = GetSystemDirectoryW(w, MAX_PATH);
    if (k && k < MAX_PATH) v.push_back(narrow(w));
    k = GetWindowsDirectoryW(w, MAX_PATH);
    if (k && k < MAX_PATH) v.push_back(narrow(w));
    DWORD len = GetEnvironmentVariableW(L"PATH", nullptr, 0);
    if (len > 1 && len < (1u << 16)) {
        std::wstring p(len, L'\0');
        p.resize(GetEnvironmentVariableW(L"PATH", &p[0], len));
        size_t at = 0;
        while (at <= p.size()) {
            size_t e = p.find(L';', at);
            if (e == std::wstring::npos) e = p.size();
            std::wstring d = p.substr(at, e - at);
            d.erase(std::remove(d.begin(), d.end(), L'"'), d.end());
            if (!d.empty()) v.push_back(narrow(d));
            at = e + 1;
        }
    }
    return v;
}

// The DLLs the game needs at start that are in none of those folders (lower case, each once). Empty when all are there
// or the exe couldn't be read.
static std::vector<std::string> missing_dlls(const std::string &exe)
{
    const std::vector<std::string> dirs = dll_dirs(exe);
    const size_t own = dir_exists(join(exe_dir(), "shared")) ? 2 : 1;   // the exe's folder and shared: our files
    std::vector<std::string> missing, seen, todo = { exe };
    for (size_t t = 0; t < todo.size() && t < 24; t++) {   // the exe, then the DLLs of ours it pulls in (a few)
        for (const std::string &raw : pe_imports(todo[t])) {
            const std::string name = lower_ascii(raw);
            if (name.rfind("api-ms-", 0) == 0 || name.rfind("ext-ms-", 0) == 0) continue;
            if (std::find(seen.begin(), seen.end(), name) != seen.end()) continue;
            seen.push_back(name);
            size_t i = 0;
            while (i < dirs.size() && !file_exists(join(dirs[i], raw))) i++;
            if (i == dirs.size()) missing.push_back(name);
            else if (i < own) todo.push_back(join(dirs[i], raw));
        }
    }
    return missing;
}

// GitHub #382 (0xC0000139, STATUS_ENTRYPOINT_NOT_FOUND): the exe (or a DLL of ours it loads) imports a function that
// the DLL found for it doesn't have - files from different COGBox versions side by side (a release unzipped partly, a
// file the antivirus put back from an older copy). Checked for our own files only (the exe's folder and shared): each
// such DLL is mapped without running its code and asked for every function its importer names. Empty = nothing found.
static std::string mismatched_imports(const std::string &exe)
{
    const std::vector<std::string> dirs = dll_dirs(exe);
    const size_t own = dir_exists(join(exe_dir(), "shared")) ? 2 : 1;
    std::vector<std::string> seen, todo = { exe };
    std::string out;
    int found = 0;
    for (size_t t = 0; t < todo.size() && t < 24 && found < 4; t++) {
        ImportSyms syms;
        pe_imports(todo[t], &syms);
        const std::string importer = todo[t].substr(todo[t].find_last_of("\\/") + 1);
        for (const auto &ds : syms) {
            const std::string name = lower_ascii(ds.first);
            if (name.rfind("api-ms-", 0) == 0 || name.rfind("ext-ms-", 0) == 0) continue;
            size_t i = 0;
            while (i < own && i < dirs.size() && !file_exists(join(dirs[i], ds.first))) i++;
            if (i >= own || i >= dirs.size()) continue;   // not one of ours
            const std::string dll = join(dirs[i], ds.first);
            if (std::find(seen.begin(), seen.end(), name) == seen.end()) { seen.push_back(name); todo.push_back(dll); }
            HMODULE h = LoadLibraryExW(widen(dll).c_str(), nullptr, DONT_RESOLVE_DLL_REFERENCES);
            if (!h) continue;
            int miss = 0;
            std::string first;
            for (const std::string &fn : ds.second)
                if (!GetProcAddress(h, fn.c_str())) { if (!miss++) first = fn; }
            FreeLibrary(h);
            if (miss && found++ < 4)
                out += (out.empty() ? "" : "; ") + importer + " needs " + std::to_string(miss) + " function(s) that " + ds.first +
                       " doesn't have (first: " + first.substr(0, 80) + ")";
        }
    }
    return out;
}

// What usually brings a missing DLL back (English: appended after the translated message, like the DLL names).
static std::string dll_fix(const std::string &name)
{
    if (name.rfind("vcruntime140", 0) == 0 || name.rfind("msvcp140", 0) == 0 || name.rfind("concrt140", 0) == 0 ||
        name.rfind("vcomp140", 0) == 0 || name.rfind("ucrtbase", 0) == 0)
        return "install the Microsoft Visual C++ 2015-2022 Redistributable (x64) from Microsoft (aka.ms/vs/17/release/vc_redist.x64.exe)";
    if (name == "d3d12core.dll" || name == "d3d12sdklayers.dll" || name == "dxcompiler.dll" || name == "dxil.dll")
        return "it ships in the COGBox zip - unzip the release again keeping every file (and check the antivirus didn't remove it)";
    if (name == "d3d12.dll" || name == "dxgi.dll" || name == "vulkan-1.dll" || name.rfind("d3dcompiler_", 0) == 0 || name.rfind("xinput", 0) == 0)
        return "part of Windows / the graphics driver - update Windows and the graphics driver";
    return "unzip the COGBox release again keeping every file, and check the antivirus didn't remove it";
}

static std::string missing_dlls_text(const std::vector<std::string> &m)
{
    std::string s;
    for (size_t i = 0; i < m.size() && i < 8; i++) s += (i ? "; " : "") + m[i] + " (" + dll_fix(m[i]) + ")";
    return s;
}

static std::vector<std::string> crash_files(const std::string &dir)
{
    std::vector<std::string> out;
    WIN32_FIND_DATAW fd;
    HANDLE f = FindFirstFileW(widen(join(dir, "crash-*")).c_str(), &fd);
    if (f == INVALID_HANDLE_VALUE) return out;
    do { if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) out.push_back(join(dir, narrow(fd.cFileName))); } while (FindNextFileW(f, &fd));
    FindClose(f);
    return out;
}

static void append_line(const std::string &file, const std::string &line)
{
    std::string have;
    read_file(file, have, 4 << 20);
    write_file(file, have + line + "\r\n");
}

// ---- the in-game menu (patch 0163 in the ports): Back + Start or F1 in the game shows these settings ----------------
// The menu file lists every setting of this game as the settings page shows it now; the game writes the ones the player
// changed to menu-changes.txt and, for "Restart to apply", menu-restart.flag, all in this play's log folder. When the
// game has closed, play_poll applies the changes to the settings and starts the game again if the flag is there.
static std::string one_line(std::string s)
{
    for (char &c : s) if (c == '\n' || c == '\r') c = ' ';
    return s;
}

static void write_menu_file(App &a, int g, gs::Version ver, const std::string &logDir)
{
    gs::Game G = (gs::Game)g;
    std::string t = "; COGBox's in-game menu for this play (written by COGBox " COGBOX_VERSION ")\r\n[menu]\r\n";
    t += std::string("game=") + game_def(g).name + "\r\n";
    t += "changes=" + join(logDir, "menu-changes.txt") + "\r\nrestart=" + join(logDir, "menu-restart.flag") + "\r\n";
    // 0.4.9 live settings: the values each option can take while the game runs, with the cvars to set (gs::live_lines)
    const std::map<std::string, std::vector<std::string>> live = gs::live_lines(G, ver, a.cur[g], a.env[g]);
    for (const gs::Option &o : gs::options(G)) {
        if (o.kind == gs::Kind::Text) continue;   // 0.4.8: typed in the launcher only (the in-game menu has no text field)
        if (o.id == "Version") continue;          // 0.6.6: one version (the title update) - nothing to choose
        gs::Availability av = gs::available(o, G, ver, a.cur[g], a.env[g]);
        double v = a.cur[g].has(o.id) ? a.cur[g].f(o.id) : o.def;
        if (o.id == "Players") v = gs::played_players(G, a.cur[g]);   // GitHub #443: the count this play has (a saved 4 in Gears 3: 2)
        std::vector<std::string> choices = o.id == "Monitor" ? monitor_choices() : o.choices;
        const char *kind = o.kind == gs::Kind::Bool ? "bool" : o.kind == gs::Kind::Choice ? "choice" : o.kind == gs::Kind::Int ? "int" : "float";
        char nums[160];
        snprintf(nums, sizeof nums, "value=%.6g\r\nmin=%.6g\r\nmax=%.6g\r\nstep=%.6g\r\ndecimals=%d\r\n", v, o.min, o.max, o.step, o.decimals);
        // the texts in the launcher's language (the game shows them as given); the tab stays English - the game matches
        // "Achievements" by it and translates its button itself (--cogbox_ui_lang)
        t += "[option]\r\nid=" + o.id + "\r\ntab=" + gs::tab_name(o.tab) + "\r\nlabel=" + one_line(tr(o.label)) + "\r\nkind=" + kind + "\r\n" + nums;
        if (!choices.empty()) {
            t += "choices=";
            // 0.6.6: a choice that is no longer offered keeps its place (the value is the index) but goes out empty -
            // the in-game menu leaves empty choices out of its list (AO: Off / Default / On; no dropped upscaler; no Match my monitor)
            auto offered = [&](size_t i) {
                if (o.id == "AO") return i <= 2;   // 0.6.7: Off is offered again (GitHub #406)
                if (o.id == "AAMode" || o.id == "Resolution") return i != 4;
                if (o.id == "FrameGen") return (int)i != gs::k_fgDropped;   // review 20 Nov: the dropped frame generation too
                if (o.id == "Players") return (int)i == (int)v || gs::choice_available(o, G, (int)i).ok;   // GitHub #443: not 3 / 4 where refused
                return true;
            };
            for (size_t i = 0; i < choices.size(); i++)
                t += (i ? "|" : "") + (!offered(i) ? std::string() : one_line(o.id == "Monitor" ? choices[i] : tr(choices[i])));
            t += "\r\n";
            // GitHub #443: the order the launcher lists them in (Render resolution and Window size by size), as indexes;
            // the values stay the indexes. A menu without order= support lists them in index order as before.
            const std::string ord = gs::menu_order_line(o, choices.size());
            if (!ord.empty()) t += "order=" + ord + "\r\n";
        }
        if (auto it = live.find(o.id); it != live.end())
            for (const std::string &l : it->second) t += "live=" + l + "\r\n";
        t += std::string("enabled=") + (av.ok ? "1" : "0") + "\r\nwhy=" + one_line(tr(av.why)) + "\r\ntip=" + one_line(tr(gs::tooltip_for(o, G, av, a.env[g]))) + "\r\n";
    }
    write_file(join(logDir, "menu.txt"), t);
}

// After a play: the in-game menu's changes into the settings; true when it asked for a restart.
static bool apply_menu_changes(App &a, int g, const std::string &logDir)
{
    std::string text;
    if (read_file(join(logDir, "menu-changes.txt"), text, 1 << 20)) {
        int n = 0;
        size_t at = 0;
        while (at < text.size()) {
            size_t nl = text.find('\n', at);
            std::string l = text.substr(at, nl == std::string::npos ? std::string::npos : nl - at);
            at = nl == std::string::npos ? text.size() : nl + 1;
            while (!l.empty() && (l.back() == '\r' || l.back() == ' ')) l.pop_back();
            size_t eq = l.find('=');
            if (eq == std::string::npos || !gs::find_option((gs::Game)g, l.substr(0, eq))) continue;
            gs::set_value((gs::Game)g, a.cur[g], l.substr(0, eq), atof(l.c_str() + eq + 1));
            n++;
        }
        if (n) {
            a.dirty[g] = true;
            settings_save(a, g);   // r50: this game's in-game changes win over another page's unsaved ones
            append_line(join(logDir, "args.txt"), "launcher: the in-game menu changed " + std::to_string(n) + " setting(s)");
        }
    }
    return file_exists(join(logDir, "menu-restart.flag"));
}

// 0.6.5: what the shaders were prepared for - the graphics API this game starts with and the adapters' drivers
// (prepared-for.txt in the game's shader cache, written when Prepare all shaders finishes)
static std::string prepared_key(App &a, int g)
{
    const std::string fp = report_graphics_fingerprint();
    if (fp.empty()) return std::string();
    return std::string(gs::runs_vulkan(a.cur[g], a.env[g]) ? "vulkan: " : "d3d12: ") + fp;
}

// Encode a single argument for CommandLineToArgvW, including trailing backslashes.
static std::wstring collection_quote(std::wstring_view argument)
{
    std::wstring quoted = L"\"";
    size_t backslashes = 0;
    for (const wchar_t ch : argument) {
        if (ch == L'\\') {
            ++backslashes;
            continue;
        }
        quoted.append(ch == L'"' ? backslashes * 2 + 1 : backslashes, L'\\');
        quoted += ch;
        backslashes = 0;
    }
    quoted.append(backslashes * 2, L'\\');
    return quoted + L'"';
}

int collection_forward_cli(int argc, wchar_t **argv)
{
    const auto exe = widen(join(exe_dir(), "Collection.exe"));
    std::wstring command = collection_quote(exe);
    for (int i = 1; i < argc; ++i) command += L" " + collection_quote(argv[i]);

    STARTUPINFOW startup{};
    startup.cb = sizeof startup;
    PROCESS_INFORMATION child{};
    if (!CreateProcessW(exe.c_str(), command.data(), nullptr, nullptr, FALSE, 0,
                        nullptr, nullptr, &startup, &child)) return 5;
    CloseHandle(child.hThread);
    DWORD code = 5;
    if (WaitForSingleObject(child.hProcess, INFINITE) == WAIT_OBJECT_0)
        GetExitCodeProcess(child.hProcess, &code);
    CloseHandle(child.hProcess);
    return static_cast<int>(code);
}

static bool collection_start(App &a, int game, const std::wstring &arguments,
                             const std::wstring &program = {}, const std::string &directory = {})
{
    if (a.run.proc || !game_is_port(game)) return false;
    const std::string root = exe_dir();
    const std::wstring exe = program.empty() ? widen(join(root, "Collection.exe")) : program;
    std::wstring command = collection_quote(exe) + L" " + arguments;
    STARTUPINFOW startup{};
    startup.cb = sizeof startup;
    PROCESS_INFORMATION child{};
    const auto workingDir = widen(directory.empty() ? root : directory);
    if (!CreateProcessW(exe.c_str(), command.data(), nullptr, nullptr, FALSE, program.empty() ? 0 : CREATE_NO_WINDOW,
                        nullptr, workingDir.c_str(), &startup, &child)) {
        set_message(a, "Não foi possível iniciar o launcher da coleção. Erro " +
                       std::to_string(GetLastError()) + ".", true);
        return false;
    }
    CloseHandle(child.hThread);
    a.run = Running{};
    a.run.proc = child.hProcess;
    a.run.game = game;
    a.run.started = unix_now();
    return true;
}

void collection_run_action(App &a, int game, const wchar_t *operation, const char *label,
                           const std::string &argument, const std::string &profile)
{
    if (!game_is_port(game)) return;
    std::wstring command = std::wstring(operation) + L" " + widen(game_def(game).key);
    if (std::wstring_view(operation) == L"--profile") {
        command = L"--profile";
    } else if (!profile.empty()) {
        if (profile.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-") != std::string::npos) return;
        command += L" " + widen(profile);
    }
    if (!argument.empty()) command += L" " + collection_quote(widen(argument));
    if (collection_start(a, game, command)) a.run.collectionAction = label;
}

void collection_update_ports(App &a, int game, PortUpdate action, const std::string &plan)
{
    const std::wstring script = widen(join(exe_dir(), "Update-Ports.ps1"));
    if (!file_exists(narrow(script))) {
        set_message(a, "O script de atualização da coleção não está disponível.", true);
        return;
    }
    wchar_t systemDirectory[MAX_PATH]{};
    const auto size = GetSystemDirectoryW(systemDirectory, MAX_PATH);
    if (size == 0 || size >= MAX_PATH) {
        set_message(a, "Não foi possível localizar o PowerShell do Windows.", true);
        return;
    }
    const auto executable = std::wstring(systemDirectory) + L"\\WindowsPowerShell\\v1.0\\powershell.exe";
    auto args = L"-NoProfile -NonInteractive -ExecutionPolicy RemoteSigned -File \"" + script +
                L"\" -Installation \"" + widen(exe_dir()) + L"\"";
    const char *label;
    switch (action) {
        case PortUpdate::Apply:
            if (plan.empty() || plan.find('"') != std::string::npos) return;
            args += L" -Plan \"" + widen(plan) + L"\"";
            label = "Atualização dos ports";
            break;
        case PortUpdate::Recover:
            args += L" -Recover";
            label = "Recuperação da atualização";
            break;
        case PortUpdate::Rollback:
            args += L" -Rollback";
            label = "Reversão da atualização";
            break;
        default:
            return;
    }
    if (collection_start(a, game, args, executable)) a.run.collectionAction = label;
}

void collection_open_native_2011(App &a)
{
    const auto &game = a.st[G_GEARS1];
    if (game.portExeDisc.empty()) return;
    const auto port = std::filesystem::path(widen(game.portExeDisc)).parent_path().u8string();
    const auto executable = join(port, "SvR2011 Launcher.exe");
    if (!file_exists(executable)) {
        set_message(a, "O launcher nativo do WWE 2011 está ausente na pasta do port.", true);
        return;
    }
    if (collection_start(a, G_GEARS1, L"", widen(executable), port))
        a.run.collectionAction = "Ferramentas do WWE 2011";
}

void collection_extract_media(App &a, int game, const std::string &source, const std::string &directory)
{
    const auto command = L"--extract " + widen(game_def(game).key) + L" " +
        collection_quote(widen(source)) + L" " + collection_quote(widen(directory));
    if (collection_start(a, game, command))
        a.run.collectionAction = "Extração para " + directory;
}

void collection_register_media(App &a, int game, const std::string &path)
{
    collection_run_action(a, game, L"--set-media", "Cadastro de mídia", path);
}

// 0.1.5: com um jogo aberto, o launcher some da tela e da barra de tarefas (continua rodando: e ele que ouve o F1).
// A janela fica minimizada, como antes, e escondida; ao voltar, reaparece minimizada e segue o caminho de sempre.
static void launcher_hide(App &a)
{
    HWND h = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(a.win), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
    if (h) ShowWindow(h, SW_HIDE);
}
static void launcher_unhide(App &a)
{
    HWND h = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(a.win), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
    if (h && !IsWindowVisible(h)) ShowWindow(h, SW_SHOWMINNOACTIVE);
}

void play_start(App &a, int g, bool prepare)
{
    if (!game_is_port(g)) return;
    if (port_updating(g)) { set_message(a, "Aguarde a atualização do port terminar.", true); return; }
    if (ptbr_working()) { set_message(a, "Aguarde a tradução ser montada.", true); return; }
    if (prepare) {
        set_message(a, "Preparação de shaders indisponível para este port.", true);
        return;
    }
    std::wstring operation = L"--launch ";
    if (g != G_GEARS1 && !a.st[g].portExeDisc.empty()) {
        const auto port = std::filesystem::path(widen(a.st[g].portExeDisc)).parent_path().u8string();
        if (file_exists(join(port, "collection-menu-v2")))
            operation = L"--launch-cogbox-menu ";
        else if (g == G_GEARS2 && file_exists(join(port, "collection-menu-v1")))
            operation = L"--launch-experimental-menu ";
    }
    SetEnvironmentVariableW(L"WWE_COLLECTION_OVERLAY", L"1");   // o Collection.exe tira o F1 do port (overlay_poll)
    if (!collection_start(a, g, operation + widen(game_def(g).key))) return;
    a.playWasMax = (SDL_GetWindowFlags(a.win) & SDL_WINDOW_MAXIMIZED) != 0;
    SDL_MinimizeWindow(a.win);
    launcher_hide(a);
}

// job 528 / to-do 20: bring the launcher's window to the front after a game closed. Windows won't let a background
// program take the front (it only flashes its taskbar button). A tap of Alt counts as this program's own input,
// joining the foreground thread's input for a moment lets SetForegroundWindow through, and a moment as a topmost
// window lifts it over anything left behind.
// true when the launcher is already in front (then the 3-second retry stops, so a click elsewhere is left alone)
static bool launcher_to_front(App &a)
{
    HWND h = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(a.win), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
    if (!h || GetForegroundWindow() == h) return true;
    if (IsIconic(h)) ShowWindow(h, SW_RESTORE);
    const DWORD me = GetCurrentThreadId();
    const HWND fgw = GetForegroundWindow();
    const DWORD fg = fgw ? GetWindowThreadProcessId(fgw, nullptr) : 0;
    if (fg && fg != me) AttachThreadInput(me, fg, TRUE);
    INPUT in[2] = {};
    in[0].type = in[1].type = INPUT_KEYBOARD;
    in[0].ki.wVk = in[1].ki.wVk = VK_MENU;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
    SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
    SetWindowPos(h, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
    SetForegroundWindow(h);
    BringWindowToTop(h);
    SetFocus(h);
    if (fg && fg != me) AttachThreadInput(me, fg, FALSE);
    return GetForegroundWindow() == h;
}

// ---- Overlay da Collection durante o jogo ----------------------------------------------------------------------------
// Como o menu em jogo do COGBox (ingame_menu.cpp), mas por fora do port: o F1 (o Collection.exe desliga o F1 do proprio
// port com --bind_svr_settings=None) traz esta janela, ja na pagina de configuracoes do jogo, por cima dele. Os ports
// leem o TOML ao abrir, entao as mudancas valem ao reiniciar o jogo (botao REINICIAR O JOGO). F1 ou Esc volta ao jogo.
// 2011: o Collection.exe passa o menu Online do port (F1 dele) para o F3 e a tela cheia exclusiva para sem borda.
static WINDOWPLACEMENT g_overlayPlacement{};   // a janela do launcher antes do overlay

static HWND launcher_hwnd(App &a)
{
    return (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(a.win), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
}

// 0.1.1: the Windows shell decides by itself whether a window covering a monitor is "full screen" and puts the taskbar
// under it; with the 2011 port (borderless window) the taskbar stayed on top of the overlay. MarkFullscreenWindow is the
// shell's own switch for this: the taskbar goes under the overlay while it is open and comes back when it closes.
static void mark_fullscreen(HWND h, bool on)
{
    static bool marked = false;   // (2008-2010 never mark it, so there is nothing to undo for them)
    if (!h || marked == on) return;
    marked = on;
    const HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    ITaskbarList2 *tb = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&tb))) && tb) {
        if (SUCCEEDED(tb->HrInit())) tb->MarkFullscreenWindow(h, on ? TRUE : FALSE);
        tb->Release();
    }
    if (SUCCEEDED(init)) CoUninitialize();
}

// 0.1.1 r2: the game's own area on the screen: the largest visible window of its process (the window in front can be a
// small notice of the port). A windowed game gives its client area, so nothing around it is copied.
static RECT game_area(HWND game)
{
    struct Find { DWORD pid; HWND best; LONGLONG area; } f{ 0, game, 0 };
    GetWindowThreadProcessId(game, &f.pid);
    EnumWindows([](HWND w, LPARAM p) -> BOOL {
        Find &found = *(Find *)p;
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        RECT c{};
        if (pid != found.pid || !IsWindowVisible(w) || IsIconic(w) || !GetClientRect(w, &c)) return TRUE;
        const LONGLONG area = (LONGLONG)c.right * c.bottom;
        if (area > found.area) { found.area = area; found.best = w; }
        return TRUE;
    }, (LPARAM)&f);
    RECT r{};
    GetClientRect(f.best, &r);
    MapWindowPoints(f.best, nullptr, (POINT *)&r, 2);
    return r;
}

// A tela na regiao do jogo (GDI, como uma captura de tela) numa textura do launcher.
// 0.1.1 r2: only `game` is copied; the rest of the monitor (taskbar, desktop, other programs) stays black.
static void overlay_capture(App &a, const RECT &r, const RECT &game)
{
    if (a.overlayShot) { SDL_DestroyTexture(a.overlayShot); a.overlayShot = nullptr; }
    const int w = r.right - r.left, h = r.bottom - r.top;
    if (w <= 0 || h <= 0) return;
    HDC screen = GetDC(nullptr), mem = CreateCompatibleDC(screen);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
    bi.bmiHeader.biWidth = w; bi.bmiHeader.biHeight = -h; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32;
    void *bits = nullptr;
    HBITMAP dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (dib && bits) {
        HGDIOBJ old = SelectObject(mem, dib);
        RECT part{};
        if (IntersectRect(&part, &r, &game))   // (a DIB section starts black)
            BitBlt(mem, part.left - r.left, part.top - r.top, part.right - part.left, part.bottom - part.top,
                   screen, part.left, part.top, SRCCOPY | CAPTUREBLT);
        SelectObject(mem, old);
        GdiFlush();
        if (SDL_Surface *sf = SDL_CreateSurfaceFrom(w, h, SDL_PIXELFORMAT_XRGB8888, bits, w * 4)) {
            a.overlayShot = SDL_CreateTextureFromSurface(a.ren, sf);
            SDL_DestroySurface(sf);
        }
    }
    if (dib) DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

// 0.1.5: a janela do jogo em execucao, pelo nome do programa do port (svr2008.exe, svr2008_vulkan.exe) - a maior visivel
// ou minimizada. Quem recebe o pedido de fechar e sempre ela, e nao a janela que estava na frente na hora do F1.
static HWND game_window(App &a)
{
    if (!a.run.proc || !a.run.collectionAction.empty() || a.run.game < 0) return nullptr;
    struct Find { std::wstring stem; HWND best; LONGLONG area; } f{ widen(game_def(a.run.game).exeName), nullptr, -1 };
    if (f.stem.size() > 4) f.stem.resize(f.stem.size() - 4);
    EnumWindows([](HWND w, LPARAM p) -> BOOL {
        Find &found = *(Find *)p;
        if (!IsWindowVisible(w) || GetWindow(w, GW_OWNER)) return TRUE;
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!proc) return TRUE;
        wchar_t path[MAX_PATH * 2];
        DWORD n = (DWORD)std::size(path);
        const bool named = QueryFullProcessImageNameW(proc, 0, path, &n) != 0;
        CloseHandle(proc);
        if (!named) return TRUE;
        const wchar_t *base = wcsrchr(path, L'\\');
        base = base ? base + 1 : path;
        if (_wcsnicmp(base, found.stem.c_str(), found.stem.size()) != 0) return TRUE;
        RECT c{};
        GetClientRect(w, &c);
        const LONGLONG area = (LONGLONG)c.right * c.bottom;
        if (area > found.area) { found.area = area; found.best = w; }
        return TRUE;
    }, (LPARAM)&f);
    return f.best;
}

void overlay_close(App &a, bool toGame)
{
    if (!a.overlay) return;
    a.overlay = false;
    if (a.modal.open && a.modal.tag == "exitgame") a.modal.open = false;   // (F1, ou o jogo fechou, com a pergunta aberta)
    if (a.overlayShot) { SDL_DestroyTexture(a.overlayShot); a.overlayShot = nullptr; }
    if (HWND h = launcher_hwnd(a)) {   // a janela volta a ser a do launcher: borda, lugar e tamanho de antes
        mark_fullscreen(h, false);
        SetWindowPos(h, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        SDL_SetWindowBordered(a.win, true);
        if (g_overlayPlacement.length) SetWindowPlacement(h, &g_overlayPlacement);
    }
    if (!toGame) return;
    SDL_MinimizeWindow(a.win);
    if (a.overlayGame && IsWindow(a.overlayGame)) {
        if (IsIconic(a.overlayGame)) ShowWindowAsync(a.overlayGame, SW_RESTORE);
        SetForegroundWindow(a.overlayGame);
    }
    launcher_hide(a);
}

static void overlay_open(App &a, HWND game)
{
    a.overlay = true;
    a.overlayGame = game;
    a.page = a.run.game;
    a.screen = SCR_PAGE;
    a.zoomTo = SCR_PAGE;
    if (a.tab > 4) a.tab = 0;
    // so o painel de configuracoes, sem borda, no meio da janela do jogo, com os cantos arredondados do painel
    // o monitor do jogo inteiro (a janela da frente pode ser um aviso do port, menor que o jogo)
    MONITORINFO mi{ sizeof mi };
    GetMonitorInfoW(MonitorFromWindow(game, MONITOR_DEFAULTTONEAREST), &mi);
    RECT gr = mi.rcMonitor;
    const int gw = gr.right - gr.left, gh = gr.bottom - gr.top;
    // 0.1.1 r2: 2011 only (the user prefers 2008-2010 as they were). The picture is taken BEFORE the launcher's window
    // comes back: restoring it takes the front from the game, Windows raises the taskbar at once, and the taskbar ended up
    // inside the frozen picture behind the panel.
    const bool is2011 = a.run.game == G_GEARS1;
    if (is2011) overlay_capture(a, gr, game_area(game));
    launcher_unhide(a);
    SDL_RestoreWindow(a.win);
    HWND h = launcher_hwnd(a);
    if (!h) return;
    g_overlayPlacement = WINDOWPLACEMENT{ sizeof(WINDOWPLACEMENT) };
    if (!GetWindowPlacement(h, &g_overlayPlacement)) g_overlayPlacement.length = 0;
    // A janela cobre a do jogo inteira (uma janela menor na frente faz o Windows mostrar a barra de tarefas por cima do
    // jogo); atras do painel fica a imagem do jogo naquele instante, escurecida (main.cpp draw_ui).
    if (!is2011) overlay_capture(a, gr, gr);
    // (uma janela maximizada nao cobre a barra de tarefas: volta ao estado normal antes de cobrir o monitor)
    if (IsZoomed(h)) ShowWindow(h, SW_SHOWNORMAL);
    SDL_SetWindowBordered(a.win, false);
    SetWindowPos(h, HWND_TOPMOST, gr.left, gr.top, gw, gh, SWP_SHOWWINDOW | SWP_FRAMECHANGED);
    if (is2011) mark_fullscreen(h, true);
    launcher_to_front(a);
    SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
}

void overlay_restart(App &a)
{
    const HWND game = a.overlay ? game_window(a) : nullptr;
    if (!game) return;
    a.restartAfter = true;
    overlay_close(a, false);
    PostMessageW(game, WM_CLOSE, 0, 0);   // o port fecha como pelo X da janela
}

// 0.1.5: SAIR DO JOGO, depois da pergunta - o mesmo pedido de fechar do REINICIAR, sem abrir de novo.
void overlay_exit(App &a)
{
    if (!a.overlay) return;
    const HWND game = game_window(a);
    overlay_close(a, false);
    a.screen = a.zoomTo = SCR_FRONT;
    a.front = a.run.game >= 0 ? a.run.game : a.front;
    a.carPos = (float)std::max(0, library_slot(a, a.front));
    a.barSel = -1;
    a.exitAt = SDL_GetTicks() + 10000;
    if (game) PostMessageW(game, WM_CLOSE, 0, 0);
}

// 0.1.5: o launcher foi aberto de novo (main.cpp, second_instance). Com um jogo aberto, mostra o painel do F1, que tem
// VOLTAR AO JOGO e SAIR DO JOGO; sem jogo, traz esta janela para a frente.
void launcher_show_again(App &a)
{
    if (!a.overlay)
        if (HWND game = game_window(a)) { overlay_open(a, game); return; }
    launcher_unhide(a);
    if (SDL_GetWindowFlags(a.win) & SDL_WINDOW_MINIMIZED) SDL_RestoreWindow(a.win);
    launcher_to_front(a);
}

// Back + Start (Share + Options): o atalho do controle do menu do port (settings_menu.h, ReadPad: BACK 0x20 + START 0x10)
// nao tem cvar. O mesmo toque abre ou fecha os dois menus (o do port tambem fecha com ele), entao a colecao fecha o do port
// com um Esc (settings_menu.h: B/Esc fecham) enviado ao jogo enquanto ele esta na frente, e so depois abre o painel; ao
// fechar o painel pelo controle, o port reabre o dele e recebe outro Esc. Controles por SDL (PlayStation, Switch, Xbox).
static bool pad_combo_held()
{
    int n = 0;
    bool held = false;
    if (SDL_JoystickID *ids = SDL_GetGamepads(&n)) {
        for (int i = 0; i < n && !held; i++) {
            SDL_Gamepad *pad = SDL_GetGamepadFromID(ids[i]);
            if (!pad) pad = SDL_OpenGamepad(ids[i]);   // (fica aberto: o launcher le os controles o tempo todo)
            if (pad && SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_BACK) && SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_START))
                held = true;
        }
        SDL_free(ids);
    }
    return held;
}

static void send_escape()
{
    INPUT in[2] = {};
    in[0].type = in[1].type = INPUT_KEYBOARD;
    in[0].ki.wVk = in[1].ki.wVk = VK_ESCAPE;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

void overlay_poll(App &a)
{
    static bool f1Was = false, comboWas = false;
    static Uint64 escAt = 0, openAt = 0;   // passos agendados do Back + Start (SDL_GetTicks)
    static HWND pendingGame = nullptr;
    const SHORT st = GetAsyncKeyState(VK_F1);   // (o bit 0: apertada desde a ultima consulta - um toque curto nao se perde)
    const bool f1 = (st & 0x8000) != 0;
    const bool pressed = (f1 && !f1Was) || (st & 1);
    f1Was = f1;
    const bool combo = pad_combo_held();   // 0.1.1: tambem no 2011
    const bool comboPressed = combo && !comboWas;
    comboWas = combo;
    if (a.exitAt && !a.run.proc) a.exitAt = 0;
    if (a.exitAt && SDL_GetTicks() >= a.exitAt) {
        a.exitAt = 0;
        set_message(a, "O jogo ainda não fechou. Se ele travou, feche pelo Gerenciador de Tarefas.", true);
    }
    if (a.restartAfter && !a.run.proc) {
        a.restartAfter = false;
        play_start(a, a.page);
        return;
    }
    const bool supported = a.run.proc && a.run.collectionAction.empty() && a.run.game >= 0;
    if (!supported) { overlay_close(a, false); escAt = openAt = 0; return; }
    HWND fg = GetForegroundWindow();
    DWORD pid = 0;
    if (fg) GetWindowThreadProcessId(fg, &pid);
    const bool ours = pid == GetCurrentProcessId();
    const Uint64 now = SDL_GetTicks();
    if (escAt && now >= escAt) { escAt = 0; if (!ours) send_escape(); }   // fecha o menu do port (o jogo na frente)
    if (openAt && now >= openAt) { openAt = 0; if (!a.overlay && pendingGame && IsWindow(pendingGame)) overlay_open(a, pendingGame); }
    if (comboPressed && !escAt && !openAt) {
        // 0.1.1: o 2011 nao tem menu no Back + Start (o dele e Back + RB, online_overlay.cpp): abre e fecha sem o Esc,
        // que o jogo leria como uma tecla de menu
        const bool portMenu = a.run.game != G_GEARS1;
        if (!a.overlay && !ours && fg) {
            if (portMenu) { pendingGame = fg; escAt = now + 150; openAt = now + 300; }
            else overlay_open(a, fg);
        }
        else if (a.overlay && ours) { overlay_close(a, true); if (portMenu) escAt = now + 300; }
        return;
    }
    if (!pressed) return;
    if (!a.overlay && !ours && fg) overlay_open(a, fg);
    else if (a.overlay && ours) overlay_close(a, true);
}

// 0.1.3: os ports 2007-2010 abrem sem icone na janela e na barra de tarefas (os exes deles nao tem nenhum; o 2011 tem o
// seu). Sem mexer nos executaveis: enquanto um deles roda, a colecao poe na janela do jogo (WM_SETICON, grande e pequeno)
// o simbolo da WWE que ja e o icone do WWECollection.exe (collection.rc). Confere a cada segundo, porque o port pode
// recriar a janela (tela cheia, troca de modo).
static HICON g_gameIconBig = nullptr, g_gameIconSmall = nullptr;
static bool game_icons_load()
{
    if (g_gameIconBig) return true;
    static bool tried = false;
    if (tried) return false;
    tried = true;
    const HINSTANCE self = GetModuleHandleW(nullptr);
    g_gameIconBig = (HICON)LoadImageW(self, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXICON), GetSystemMetrics(SM_CYICON), 0);
    g_gameIconSmall = (HICON)LoadImageW(self, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), 0);
    if (!g_gameIconSmall) g_gameIconSmall = g_gameIconBig;
    return g_gameIconBig != nullptr;
}

struct IconSearch { std::wstring exe; int count, windows; };
static BOOL CALLBACK icon_window(HWND h, LPARAM lp)
{
    auto *s = reinterpret_cast<IconSearch *>(lp);
    if (!IsWindowVisible(h) || GetWindow(h, GW_OWNER)) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return TRUE;
    wchar_t path[MAX_PATH * 2];
    DWORD n = (DWORD)std::size(path);
    const bool named = QueryFullProcessImageNameW(p, 0, path, &n) != 0;
    CloseHandle(p);
    if (!named) return TRUE;
    const wchar_t *base = wcsrchr(path, L'\\');
    base = base ? base + 1 : path;
    // (svr2008.exe ou svr2008_vulkan.exe: o nome do port sem o .exe, no começo)
    if (_wcsnicmp(base, s->exe.c_str(), s->exe.size()) != 0) return TRUE;
    // o icone da janela e o nosso? se nao for (janela nova, ou o port trocou), poe de novo
    DWORD_PTR iconBig = 0, iconSmall = 0;
    SendMessageTimeoutW(h, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG, 200, &iconBig);
    SendMessageTimeoutW(h, WM_GETICON, ICON_SMALL, 0, SMTO_ABORTIFHUNG, 200, &iconSmall);
    if ((HICON)iconBig != g_gameIconBig || (HICON)iconSmall != g_gameIconSmall) {
        SendMessageTimeoutW(h, WM_SETICON, ICON_BIG, (LPARAM)g_gameIconBig, SMTO_ABORTIFHUNG, 200, nullptr);
        SendMessageTimeoutW(h, WM_SETICON, ICON_SMALL, (LPARAM)g_gameIconSmall, SMTO_ABORTIFHUNG, 200, nullptr);
        s->count++;
    }
    s->windows++;
    return TRUE;
}

static void game_icon_poll(App &a)
{
    static Uint64 next = 0;
    if (!a.run.proc || !a.run.collectionAction.empty() || a.run.game < 0 || a.run.game == G_GEARS1) return;
    const Uint64 now = SDL_GetTicks();
    if (now < next) return;
    next = now + 1000;
    if (!game_icons_load()) return;
    std::wstring stem = widen(game_def(a.run.game).exeName);
    if (stem.size() > 4) stem.resize(stem.size() - 4);
    IconSearch s{ stem, 0, 0 };
    EnumWindows(icon_window, reinterpret_cast<LPARAM>(&s));
}

void play_poll(App &a)
{
    game_icon_poll(a);   // 0.1.3
    if (a.raiseUntil) {   // to-do 20
        // review 0.4.5: at most every 250 ms, and given up once another program has the front (the player chose it)
        static uint64_t next = 0;
        HWND fg = GetForegroundWindow();
        DWORD pid = 0;
        if (fg) GetWindowThreadProcessId(fg, &pid);
        // 0.6.0 (Shagg: COGBox didn't come back after quitting in game): for the first 1.5 s after the game ends, a
        // window that grabs the front (the desktop, an overlay, the closing game's helper) doesn't count as the player's
        // choice; after that a click on another program still stops the retry.
        const bool settling = SDL_GetTicks() + 1500 < a.raiseUntil;   // raiseUntil = game end + 3000 ms
        const bool other = !settling && fg && pid != GetCurrentProcessId() && pid != a.raisePid;
        if (a.run.proc || SDL_GetTicks() >= a.raiseUntil || other) a.raiseUntil = 0;
        else if (SDL_GetTicks() >= next) { next = SDL_GetTicks() + 250; if (launcher_to_front(a)) a.raiseUntil = 0; }
    }
    if (!a.run.proc || WaitForSingleObject(a.run.proc, 0) != WAIT_OBJECT_0) return;
    DWORD code = 0;
    bool known = GetExitCodeProcess(a.run.proc, &code) != 0;
    a.raisePid = GetProcessId(a.run.proc);   // review 0.4.5: the closing game's windows don't count as "another program"
    CloseHandle(a.run.proc);
    a.run.proc = nullptr;
    if (!a.run.collectionAction.empty()) {
        port_version_refresh();   // (uma troca de programas do port pode ter terminado)
        const bool accepted = known && code == 0;
        if (accepted) refresh_games(a, false);
        const auto message = accepted ? trf("{1}: concluído.", { tr(a.run.collectionAction) })
                                       : trf("{1}: falhou (código {2}).", { tr(a.run.collectionAction), std::to_string(code) });
        a.run.collectionAction.clear();
        set_message(a, message, !accepted);
        return;
    }
    if (known && code == 0) {
        a.ini.seti("LastPlayed", game_def(a.run.game).key, a.run.started);
        a.ini.save();
    } else {
        set_message(a, trf("A sessão não terminou normalmente. Código {1}.", { std::to_string(code) }), true);
    }
    launcher_unhide(a);
    SDL_RestoreWindow(a.win);
    if (a.fullscreen) SDL_SetWindowFullscreen(a.win, true);
    if (a.playWasMax && !a.fullscreen) SDL_MaximizeWindow(a.win);
    a.raiseUntil = SDL_GetTicks() + 3000;
    if (a.closeAfterPlay) {
        a.exitCode = known ? static_cast<int>(code) : 5;
        a.quit = true;
    }
}

void play_answer(App &a, const Modal &m)
{
    std::string dir = m.data.substr(0, m.data.find('\n'));
    std::string what = m.data.find('\n') == std::string::npos ? "" : m.data.substr(m.data.find('\n') + 1);
    if (m.answer == 0) {
        std::string zip, err;
        if (make_report(a, m.game, dir, what, zip, err)) report_share(a, m.game, zip, what);
        else set_message(a, "Couldn't make the report: " + err, true);
    } else if (m.answer == 1) open_folder(a, dir);
}

std::string newest_session(int g)
{
    std::string best;
    WIN32_FIND_DATAW fd;
    HANDLE f = FindFirstFileW(widen(join(game_logs_dir(g), "*")).c_str(), &fd);
    if (f == INVALID_HANDLE_VALUE) return "";
    do {
        std::string n = narrow(fd.cFileName);
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && n.size() == 15 && n[8] == '-' && n > best) best = n;
    } while (FindNextFileW(f, &fd));
    FindClose(f);
    return best.empty() ? "" : join(game_logs_dir(g), best);
}

static std::string displays_text()
{
    std::string s;
    int n = 0;
    SDL_DisplayID *ids = SDL_GetDisplays(&n);
    for (int i = 0; ids && i < n; i++) {
        const SDL_DisplayMode *m = SDL_GetDesktopDisplayMode(ids[i]);
        char b[160];
        snprintf(b, sizeof b, "Display %d: %dx%d at %.0f Hz%s\r\n", i + 1, m ? m->w : 0, m ? m->h : 0, m ? m->refresh_rate : 0.0f,
                 ids[i] == SDL_GetPrimaryDisplay() ? " (main)" : "");
        s += b;
    }
    if (ids) SDL_free(ids);
    return s;
}

bool make_report(App &a, int g, const std::string &session, const std::string &what, std::string &zip, std::string &err, bool collect)
{
    const GameDef &d = game_def(g);
    GameState &st = a.st[g];
    std::vector<ReportFile> files;
    // the session's own files (log, args.txt, crash reports and dumps)
    WIN32_FIND_DATAW fd;
    HANDLE f = FindFirstFileW(widen(join(session, "*")).c_str(), &fd);
    if (f != INVALID_HANDLE_VALUE) {
        do {
            if (fd.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) continue;   // no links (review 15)
            std::string n = narrow(fd.cFileName), lo = n;
            for (char &c : lo) c = (char)tolower((unsigned char)c);
            bool text = lo.size() > 4 && (lo.rfind(".txt") == lo.size() - 4 || lo.rfind(".log") == lo.size() - 4 || lo.rfind(".toml") == lo.size() - 5 ||
                                          lo.rfind(".csv") == lo.size() - 4);   // .csv: the frame log's per-frame file
            files.push_back({ "session/" + n, join(session, n), text });
        } while (FindNextFileW(f, &fd));
        FindClose(f);
    }
    if (collect) {   // Shagg 23 Nov (docs/logging.md): the bug-report zip - the Everything level's screenshots too (newest 40)
        std::vector<std::string> shots;
        HANDLE s = FindFirstFileW(widen(join(join(session, "shots"), "*.png")).c_str(), &fd);
        if (s != INVALID_HANDLE_VALUE) {
            do {
                if (!(fd.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT))) shots.push_back(narrow(fd.cFileName));
            } while (FindNextFileW(s, &fd));
            FindClose(s);
        }
        std::sort(shots.begin(), shots.end());
        for (size_t i = shots.size() > 40 ? shots.size() - 40 : 0; i < shots.size(); i++)
            files.push_back({ "session/shots/" + shots[i], join(join(session, "shots"), shots[i]), false });
        files.push_back({ "launcher/padlog.txt", join(exe_dir(), "padlog.txt"), true });   // COGBOX_PADLOG=1 (front.cpp), when there
    }
    files.push_back({ "settings.ini", join(exe_dir(), "settings.ini"), true });
    std::string sys = "Game: " + std::string(d.name) + "\r\nSession: " + session.substr(session.find_last_of('\\') + 1) + "\r\n";
    if (!what.empty()) sys += "What happened (the launcher's reading): " + what + "\r\n";
    sys += "COGBox: " COGBOX_VERSION "\r\nPort: " + st.exe() + "\r\n\r\n" + report_system_text(displays_text()) + "\r\n";
    for (const std::string &l : proton::report_lines(a.proton)) sys += l + "\r\n";   // proton049: Proton / Wine version, Steam Deck model
    if (a.wine) sys += "\r\n";
    {   // Shagg 31 Oct: name the experimental settings that were on, so a report shows them at once
        const gs::Settings &cs = a.cur[g];
        std::string exp;
        // Vulkan: experimental again in Gears 3 and Judgment (Shagg 3 Nov), not in Gears 1 / 2
        if (cs.i("Api") == 1 && (g == G_GEARS3 || g == G_JUDGMENT) && !a.wine) exp += "Vulkan, ";   // (the Proton path is Vulkan)
        // DLSS experimental again (Shagg 3 Nov: flickering in Gears 1 #147 and Judgment, smearing in Gears 3 #150); SMAA T2x is not
        if (cs.i("AAMode") >= 2 && cs.i("AAMode") <= 3) exp += std::string(cs.i("AAMode") == 2 ? "FSR" : "DLSS") + ", ";
        if (cs.i("FrameGen") > 0) exp += "frame generation, ";
        if (cs.b("HDR")) exp += "HDR, ";   // 0.4.6: experimental in all four games
        sys += "Experimental settings on: " + (exp.empty() ? std::string("none") : exp.substr(0, exp.size() - 2)) + "\r\n\r\n";
    }
    // the game files' fingerprints (never the files)
    sys += std::string("Game files: ") + (st.dataDir.empty() ? "none" : st.xexMatch ? "the expected release" : "a different release (default.xex " +
           cached_sha1(a.ini, join(st.dataDir, "default.xex")) + ", " + std::to_string(file_size(join(st.dataDir, "default.xex"))) + " bytes)") + "\r\n";
    // GitHub #138: always the update's SHA-1 and size, and "expected" only for the port's own update - a file from the
    // reported-working list or one the player confirmed is named as such (#138's TU1 file was listed as "expected").
    const std::string xexpPath = st.updateDir.empty() ? "" : join(st.updateDir, "default.xexp");
    const std::string xexpSha = xexpPath.empty() ? "" : cached_sha1(a.ini, xexpPath);
    sys += std::string(d.updateName) + ": " + (st.updateDir.empty() ? "none" :
           std::string(xexpSha == d.xexp.sha1 ? "the expected update" : st.xexpMatch ? "a reported-working update" :
                       st.xexpConfirmed ? "a different update the player confirmed works" : "a different update") +
           " (default.xexp " + xexpSha + ", " + std::to_string(file_size(xexpPath)) + " bytes)") + "\r\n";
    sys += "\r\nMade by COGBox at " + now_stamp() + ". Your Windows user name and PC name are replaced (x's in crash dumps).\r\n";
    std::string name = std::string(collect ? "CogBox-logs-" : "CogBox-report-") + d.dir + "-" + now_stamp() + ".zip";
    // 0.2.1: under Proton / Wine the "desktop" is hidden inside the game's prefix - use COGBox's own reports folder.
    // The bug-report zip (collect) always goes there (Shagg 23 Nov: "under the COGBox folder").
    std::string dir = (a.wine || collect) ? join(exe_dir(), "reports") : desktop_dir();
    if (a.wine || collect) make_dirs(dir);
    zip = join(dir, name);
    // the profiles' gamertags are taken out too (docs/logging.md)
    const gs::Environment &e = a.env[g];
    return report_write(files, sys, zip, err, { e.gamertag, e.gamertags[0], e.gamertags[1], e.gamertags[2] });
}
