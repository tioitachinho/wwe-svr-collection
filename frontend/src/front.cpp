#include <filesystem>
// COGBox - the front screen: the games as boxes on a turning carousel, with Play and Settings under the one in
// front. Each box is drawn flat, then every vertex of it is carried through a small 3D turn and perspective, so the
// cover, its spine and its reflection on the floor bend together.
#include "app.h"
#include "theme.h"
#include "i18n.h"   // 0.2.0
#include "update.h"
#include "social_client.h"   // 0.6.0: social_stop (deleting a profile)
#include "profiles.h"   // 0.6.0: profile_dir (deleting a profile)
#include "fabricator_state.h"   // the FABRICATOR button's job figure
#include "imgui_internal.h"
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_NO_STDIO
#include "stb_image.h"

#include <array>
#include <cmath>
#include <algorithm>
#include <cstdio>

static const float kCoverAspect = 0.70f;      // an Xbox 360 case: about 0.70 wide per 1 high
static const float kDepth = 0.075f;           // the case's thickness, per height

// ---- covers ----------------------------------------------------------------------------------------------------------
// 0.1.5: o fundo dos jogos com um desfoque leve (o nivel escolhido pelo usuario: 2 px numa janela de 1280). Tres medias
// moveis por linha e por coluna, que juntas dao um desfoque suave; so a copia na memoria muda, nunca o arquivo da arte.
// Uma arte grande e reduzida pela metade antes (o desfoque esconde a diferenca), para a coleção abrir rapido.
static void soften(unsigned char *px, int &w, int &h)
{
    while (w > 2048 && h > 2) {
        const int w2 = w / 2, h2 = h / 2;
        for (int y = 0; y < h2; y++) {
            const unsigned char *a = px + (size_t)y * 2 * w * 4, *b = a + (size_t)w * 4;
            unsigned char *o = px + (size_t)y * w2 * 4;   // (nunca passa a frente do que ainda sera lido)
            for (int x = 0; x < w2; x++)
                for (int c = 0; c < 4; c++) o[x * 4 + c] = (unsigned char)((a[x * 8 + c] + a[x * 8 + 4 + c] + b[x * 8 + c] + b[x * 8 + 4 + c] + 2) / 4);
        }
        w = w2; h = h2;
    }
    const float sigma = 2.0f * w / 1280.0f;
    const int r = std::max(1, (int)(sqrtf(4.0f * sigma * sigma + 1.0f) * 0.5f));   // (3 passagens de largura 2r + 1)
    const unsigned mul = 65536u / (2 * r + 1) + 1;
    const size_t row = (size_t)w * 4;
    std::vector<unsigned char> from((size_t)std::max(w, h) * 4);
    for (int y = 0; y < h; y++) {   // as linhas
        unsigned char *p = px + y * row;
        for (int pass = 0; pass < 3; pass++) {
            memcpy(from.data(), p, row);
            for (int c = 0; c < 3; c++) {
                unsigned sum = 0;
                for (int k = -r; k <= r; k++) sum += from[(size_t)std::clamp(k, 0, w - 1) * 4 + c];
                for (int x = 0; x < w; x++) {
                    p[x * 4 + c] = (unsigned char)((sum * mul) >> 16);
                    sum += from[(size_t)std::min(x + r + 1, w - 1) * 4 + c];
                    sum -= from[(size_t)std::max(x - r, 0) * 4 + c];
                }
            }
        }
    }
    std::vector<unsigned char> copy((size_t)h * row);   // as colunas, uma linha inteira por vez
    std::vector<unsigned> sums(row);
    for (int pass = 0; pass < 3; pass++) {
        memcpy(copy.data(), px, copy.size());
        std::fill(sums.begin(), sums.end(), 0u);
        for (int k = -r; k <= r; k++) {
            const unsigned char *q = &copy[std::clamp(k, 0, h - 1) * row];
            for (size_t x = 0; x < row; x++) sums[x] += q[x];
        }
        for (int y = 0; y < h; y++) {
            unsigned char *o = px + y * row;
            const unsigned char *in = &copy[std::min(y + r + 1, h - 1) * row], *out = &copy[std::max(y - r, 0) * row];
            for (size_t x = 0; x < row; x++) { o[x] = (unsigned char)((sums[x] * mul) >> 16); sums[x] += in[x]; sums[x] -= out[x]; }
        }
    }
    for (size_t i = 3; i < (size_t)h * row; i += 4) px[i] = 255;   // (o fundo cobre a janela inteira)
}

static SDL_Texture *load_texture(SDL_Renderer *ren, const std::string &path, int &w, int &h, bool soft = false)
{
    std::string data;
    if (!read_file(path, data, 32u << 20)) return nullptr;
    int n = 0;
    unsigned char *px = stbi_load_from_memory((const unsigned char *)data.data(), (int)data.size(), &w, &h, &n, 4);
    if (!px) return nullptr;
    // 0.5.0: HD box art (up to ~2900 px tall) is halved with a 2x2 average while it stays at least 1200 px tall, so a
    // linear-filtered draw at cover size doesn't shimmer and the GPU texture stays small.
    while (h / 2 >= 1200 && w >= 2) {
        int nw = w / 2, nh = h / 2;
        for (int y = 0; y < nh; y++)
            for (int x = 0; x < nw; x++)
                for (int c = 0; c < 4; c++) {
                    const unsigned char *a = px + ((size_t)(2 * y) * w + 2 * x) * 4 + c, *b = a + (size_t)w * 4;
                    px[((size_t)y * nw + x) * 4 + c] = (unsigned char)((a[0] + a[4] + b[0] + b[4] + 2) / 4);
                }
        w = nw; h = nh;
    }
    if (soft) soften(px, w, h);
    SDL_Texture *t = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, w, h);
    if (t) {
        SDL_UpdateTexture(t, nullptr, px, w * 4);
        SDL_SetTextureScaleMode(t, SDL_SCALEMODE_LINEAR);
    }
    stbi_image_free(px);
    return t;
}

// Prefer imported images, then the x360db box art and any legacy download.
struct CoverFileStamp {
    uint64_t time = 0;
    uint64_t size = 0;
    bool present = false;

    bool operator==(const CoverFileStamp &other) const {
        return time == other.time && size == other.size && present == other.present;
    }
};

template<size_t N>
static void refresh_cover(App &a, Cover &cover, const std::string &base,
                          const char *const (&suffixes)[N], std::array<CoverFileStamp, N> &previous, bool force, bool soft = false)
{
    std::array<CoverFileStamp, N> current{};
    for (size_t i = 0; i < N; ++i) {
        WIN32_FILE_ATTRIBUTE_DATA data{};
        if (GetFileAttributesExW(widen(base + suffixes[i]).c_str(), GetFileExInfoStandard, &data) &&
            !(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            current[i] = { (uint64_t(data.ftLastWriteTime.dwHighDateTime) << 32) | data.ftLastWriteTime.dwLowDateTime,
                           (uint64_t(data.nFileSizeHigh) << 32) | data.nFileSizeLow, true };
        }
    }
    const bool hasFile = std::any_of(current.begin(), current.end(),
                                     [](const CoverFileStamp &stamp) { return stamp.present; });
    if (!force && current == previous && (cover.tex || !hasFile)) return;
    previous = current;
    if (cover.tex) SDL_DestroyTexture(cover.tex);
    cover = Cover{};
    for (size_t i = 0; i < N; ++i) {
        if (!current[i].present) continue;
        cover.tex = load_texture(a.ren, base + suffixes[i], cover.w, cover.h, soft);
        if (cover.tex) break;
    }
}

static void update_covers(App &a, bool force)
{
    static const char *const covers[] = { ".png", ".jpg", ".jpeg", "-boxart.jpg", "-download" };
    static const char *const backdrops[] = { "-background.png", "-background-hd.png", "-background.jpg" };
    static std::array<std::array<CoverFileStamp, std::size(covers)>, G_ALL> coverFiles;
    static std::array<std::array<CoverFileStamp, std::size(backdrops)>, G_ALL> backdropFiles;
    const auto dir = join(exe_dir(), "covers");
    for (int g = 0; g < G_ALL; ++g) {
        const auto base = join(dir, game_def(g).key);
        refresh_cover(a, a.cover[g], base, covers, coverFiles[g], force);
        refresh_cover(a, a.backdrop[g], base, backdrops, backdropFiles[g], force, true);
    }
}

void covers_load(App &a) { update_covers(a, false); }
static SDL_Texture *g_wweLogo = nullptr;     // 0.1.2: o simbolo da WWE no canto (brand_draw)
static SDL_Renderer *g_wweLogoRen = nullptr;
void covers_reload_after_device_reset(App &a) { g_wweLogoRen = nullptr; g_wweLogo = nullptr; update_covers(a, true); }

// GitHub #241: a picture (.png / .jpg) dropped on the launcher becomes that game's own cover (covers\gears2.png etc.),
// e.g. a SteamGridDB 600x900 PNG. Any other own cover of that game is replaced. False if it isn't a picture we can read.
bool cover_set_from_file(App &a, int g, const std::string &path)
{
    if (g < 0 || g >= G_ALL) return false;
    std::string ext = path.size() > 4 ? path.substr(path.find_last_of('.') == std::string::npos ? path.size() : path.find_last_of('.')) : "";
    for (char &c : ext) c = (char)tolower((unsigned char)c);
    if (ext != ".png" && ext != ".jpg" && ext != ".jpeg") return false;
    std::string data;
    if (!read_file(path, data, 32u << 20)) return false;
    int w = 0, h = 0, n = 0;
    if (!stbi_info_from_memory((const unsigned char *)data.data(), (int)data.size(), &w, &h, &n) || w < 16 || h < 16) return false;
    std::string dir = join(exe_dir(), "covers"), k = game_def(g).key;
    make_dirs(dir);
    if (!write_file(join(dir, k + (ext == ".png" ? ".png" : ".jpg")), data)) return false;
    for (const char *o : { ".png", ".jpg", ".jpeg" })   // the old own cover in another format would still win over the new one
        if (std::string(o) != (ext == ".png" ? ".png" : ".jpg")) DeleteFileW(widen(join(dir, k + o)).c_str());
    covers_load(a);
    return true;
}

// x360db provides box art for identification in local game libraries. See BUILD.md.
#include <winhttp.h>
static std::atomic<int> g_artState{0};   // 0 idle, 1 working, 2 done, 3 failed
static bool http_get_from(const wchar_t *host, const std::wstring &path, std::string &out, bool follow = false)
{
    out.clear();
    bool ok = false;
    HINTERNET s = WinHttpOpen(L"WWE Collection", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!s) return false;
    WinHttpSetTimeouts(s, 8000, 8000, 10000, 20000);
    HINTERNET c = WinHttpConnect(s, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    HINTERNET r = c ? WinHttpOpenRequest(c, L"GET", path.c_str(), NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE) : NULL;
    // (follow: so a release da Colecao no GitHub, que redireciona ao servidor de arquivos dele; nunca de https para http)
    DWORD redirect = follow ? WINHTTP_OPTION_REDIRECT_POLICY_DISALLOW_HTTPS_TO_HTTP : WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    if (r && WinHttpSetOption(r, WINHTTP_OPTION_REDIRECT_POLICY, &redirect, sizeof redirect) &&
        WinHttpSendRequest(r, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) && WinHttpReceiveResponse(r, NULL)) {
        DWORD status = 0, size = sizeof status;
        WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX);
        if (status == 200) {
            ok = true;
            char buf[65536];
            for (;;) {
                DWORD got = 0;
                if (!WinHttpReadData(r, buf, sizeof buf, &got)) { ok = false; break; }
                if (!got) break;
                out.append(buf, got);
                if (out.size() > (16u << 20)) { ok = false; break; }
            }
        }
    }
    if (r) WinHttpCloseHandle(r);
    if (c) WinHttpCloseHandle(c);
    WinHttpCloseHandle(s);
    return ok && !out.empty();
}

// COGBox art_download_start (front.cpp, MIT): a capa e o fundo de cada jogo no x360db, e por cima as imagens maiores
// escolhidas a dedo no LaunchBox Games Database (images.launchbox-app.com), por URL fixa. Nada e hospedado pela Colecao.
// Adaptacao WWE: um arquivo somente leitura (as artes aprovadas da montagem privada) nunca e sobrescrito, e um fundo
// <ano>-background.png do usuario continua valendo sobre o -background.jpg baixado (update_covers).
static const struct { const char *key, *suffix; const wchar_t *path; } kArtHd[] = {
    { "2008", "-boxart.jpg",     L"/80f29d76-382e-4073-90e7-b5862ee861c0.jpg" },   // capa NA 640x904
    { "2009", "-boxart.jpg",     L"/9fda1831-3374-49aa-bef0-18e145107a1c.jpg" },   // capa NA 640x907
    { "2011", "-boxart.jpg",     L"/3bd94045-5edd-4464-b33d-774e3f966482.jpg" },   // capa NA 1000x1409
    { "2011", "-background.jpg", L"/b159739e-cb34-4ce1-b089-718cfbc1925a.jpg" },   // papel de parede oficial THQ 1920x1200
};   // 2010: a capa NA do LaunchBox e um PNG reconstruido e os fundos sao montagens de fas; fica o x360db

// As capas e fundos restaurados do usuario, publicados como arquivos da release "artes" do repositorio da Colecao
// (decisao do usuario, 01/12/2026: ele hospeda as proprias artes e as retira se pedirem). Primeira fonte; se a release
// ainda nao existir ou falhar, ficam o LaunchBox e o x360db abaixo. O fundo e PNG e vai para <ano>-background-hd.png,
// para um <ano>-background.png proprio do jogador continuar valendo.
static const wchar_t kArtRelease[] = L"/tioitachinho/wwe-svr-collection/releases/download/artes/";

static bool art_png_ok(const std::string &data);
static bool art_jpeg_ok(const std::string &data)
{
    const auto *bytes = reinterpret_cast<const unsigned char *>(data.data());
    const auto length = static_cast<int>(data.size());
    int w = 0, h = 0, n = 0;
    if (length < 3 || bytes[0] != 0xff || bytes[1] != 0xd8 || !stbi_info_from_memory(bytes, length, &w, &h, &n) ||
        w < 16 || h < 16 || w > 4096 || h > 4096) return false;
    auto *pixels = stbi_load_from_memory(bytes, length, &w, &h, &n, 4);
    if (!pixels) return false;
    stbi_image_free(pixels);
    return true;
}

static bool art_png_ok(const std::string &data)
{
    const auto *bytes = reinterpret_cast<const unsigned char *>(data.data());
    const auto length = static_cast<int>(data.size());
    int w = 0, h = 0, n = 0;
    static const unsigned char kPng[8] = { 0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a };
    if (length < 8 || memcmp(bytes, kPng, 8) != 0 || !stbi_info_from_memory(bytes, length, &w, &h, &n) ||
        w < 16 || h < 16 || w > 4096 || h > 4096) return false;
    auto *pixels = stbi_load_from_memory(bytes, length, &w, &h, &n, 4);
    if (!pixels) return false;
    stbi_image_free(pixels);
    return true;
}

static bool art_write(const std::string &file, const std::string &data)
{
    const DWORD attr = GetFileAttributesW(widen(file).c_str());
    if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_READONLY)) return true;   // arte protegida: fica como esta
    return write_file(file, data);
}

// Uma imagem do jogo: "boxart" ou "background". Devolve se gravou.
static bool art_download_one(int game, const char *what)
{
    const auto &def = game_def(game);
    char titleId[9];
    std::snprintf(titleId, sizeof titleId, "%08X", def.titleId);
    const std::string suffix = std::string("-") + what + ".jpg";
    const auto dir = join(exe_dir(), "covers");
    const auto file = join(dir, std::string(def.key) + suffix);
    std::string data;
    // Feed synthetic artwork only in the existing screenshot test mode.
    if (const char *fixture = getenv("COGBOX_SHOT") ? getenv("COGBOX_SHOT_COVER_FIXTURE") : nullptr) {
        const std::string name = titleId + (std::string(what) == "boxart" ? std::string(".jpg") : "-" + std::string(what) + ".jpg");
        if (!read_file(join(fixture, name), data, 16u << 20) || !art_jpeg_ok(data)) return false;
        make_dirs(dir);
        return art_write(file, data);
    }
    {   // 1) a release "artes" da Colecao (as artes restauradas do usuario)
        const bool box = std::string(what) == "boxart";
        const std::string name = std::string(def.key) + (box ? "-boxart.jpg" : "-background.png");
        if (http_get_from(L"github.com", kArtRelease + widen(name), data, true) && (box ? art_jpeg_ok(data) : art_png_ok(data))) {
            make_dirs(dir);
            return art_write(box ? file : join(dir, std::string(def.key) + "-background-hd.png"), data);
        }
    }
    for (const auto &h : kArtHd)
        if (!strcmp(h.key, def.key) && suffix == h.suffix && http_get_from(L"images.launchbox-app.com", h.path, data) &&
            art_jpeg_ok(data)) { make_dirs(dir); return art_write(file, data); }
    const auto path = L"/titles/" + widen(titleId) + L"/artwork/" + widen(what) + L".jpg";
    const bool fetched = http_get_from(L"xenia-manager.github.io", L"/gamesdatabase" + path, data) ||
                         http_get_from(L"raw.githubusercontent.com", L"/xenia-manager/x360db/main" + path, data);
    if (!fetched || !art_jpeg_ok(data)) return false;
    make_dirs(dir);
    return art_write(file, data);
}

// 0.1.2 (pedido do usuario): nada e baixado sozinho. BAIXAR CAPAS baixa a capa e o fundo so do jogo escolhido no
// carrossel, e so depois que a ISO dele foi adicionada; cada jogo (2007 a 2011) a seu tempo. As fontes e a gravacao sao as
// mesmas do COGBox (art_download_one acima).
static bool art_download_start(int game)
{
    if (game < 0 || game >= G_ALL) return false;
    const std::vector<std::pair<int, const char *>> games = { { game, "boxart" }, { game, "background" } };
    int idle = 0;
    if (!g_artState.compare_exchange_strong(idle, 1)) return false;
    std::thread([games] {
        size_t downloaded = 0;
        for (const auto &[g, what] : games) downloaded += art_download_one(g, what);
        g_artState = downloaded == games.size() ? 2 : downloaded == 0 ? 3 : 4;
    }).detach();
    return true;
}

void collection_download_covers(App &a)
{
    const int g = a.front;
    if (g < 0 || g >= G_ALL) return;
    if (a.st[g].dataDir.empty() && a.st[g].ready != R_COPY_MISSING) {
        set_message(a, trf("Adicione a ISO do {1} antes de baixar a capa e o fundo dele.", { game_def(g).shortName }), true);
        return;
    }
    if (art_download_start(g))
        set_message(a, trf("Baixando a capa e o fundo do {1}…", { game_def(g).shortName }), false);
}

int art_download_poll()
{
    int s = g_artState.load();
    if (s >= 2) g_artState = 0;
    return s;
}

// ---- the 3D carry ----------------------------------------------------------------------------------------------------
struct Proj {
    ImVec2 c;          // the box's centre on screen
    float H;           // its height on screen when facing straight on
    float yaw;         // radians; > 0 turns its right edge away
    float f;           // focal length
    ImVec2 flat0;      // where the flat drawing was made (top-left), and its size
    ImVec2 flatSize;
    ImVec2 map(float u, float v, float z) const   // u, v in -0.5..0.5 of the cover; z towards the back, per height
    {
        float x = u * H * kCoverAspect, zz = z * H;
        float xr = x * cosf(yaw) + zz * sinf(yaw), zr = -x * sinf(yaw) + zz * cosf(yaw);
        float k = f / (f + zr);
        return ImVec2(c.x + xr * k, c.y + v * H * k);
    }
};

// Carries the vertices [v0, end) drawn flat in p.flat0..+flatSize onto the face at depth z; 'fade' (reflection)
// multiplies alpha by how far down the cover a vertex is.
static void carry(ImDrawList *dl, int v0, const Proj &p, float z, bool mirror, float fadeTop, float fadeBottom)
{
    for (int i = v0; i < dl->VtxBuffer.Size; i++) {
        ImDrawVert &vt = dl->VtxBuffer[i];
        float u = (vt.pos.x - p.flat0.x) / p.flatSize.x - 0.5f, v = (vt.pos.y - p.flat0.y) / p.flatSize.y - 0.5f;
        if (mirror) {
            float t = v + 0.5f;   // 0 at the cover's top .. 1 at its bottom; the mirror shows the bottom nearest the floor
            float al = fadeBottom + (fadeTop - fadeBottom) * (1.0f - t);
            al = std::max(0.0f, std::min(1.0f, al));
            vt.col = (vt.col & 0x00FFFFFF) | ((ImU32)(((vt.col >> 24) & 0xFF) * al) << 24);
            v = 1.0f - v;      // below the box: its bottom edge touches the box's
        }
        vt.pos = p.map(u, v, z);
    }
}

// The cover drawn flat in a w x h rectangle at 'o': the player's scan, or one made from shapes and type.
static void draw_cover_flat(App &a, ImDrawList *dl, int g, ImVec2 o, float w, float h, float light)
{
    const Cover &cv = a.cover[g];
    ImU32 shade = U(ImVec4(light, light, light, 1));
    if (cv.tex) {
        // GitHub #241: a picture of another shape (a SteamGridDB 600x900 is 0.67 wide per 1 high) is cropped to the case
        // from its middle, not stretched
        float ua = 0, us = 1, va = 0, vs = 1;
        if (cv.w > 0 && cv.h > 0 && w > 0 && h > 0) {
            float img = (float)cv.w / cv.h, box = w / h;
            if (img > box) { us = box / img; ua = (1 - us) * 0.5f; }
            else { vs = img / box; va = (1 - vs) * 0.5f; }
        }
        // thin vertical strips, so the picture bends with the turn instead of skewing as two triangles
        const int strips = 24;
        for (int i = 0; i < strips; i++) {
            float u0 = (float)i / strips, u1 = (float)(i + 1) / strips;
            for (int j = 0; j < 4; j++) {
                float t0 = j / 4.0f, t1 = (j + 1) / 4.0f;
                dl->AddImage((ImTextureID)(intptr_t)cv.tex, ImVec2(o.x + u0 * w, o.y + t0 * h), ImVec2(o.x + u1 * w, o.y + t1 * h),
                             ImVec2(ua + u0 * us, va + t0 * vs), ImVec2(ua + u1 * us, va + t1 * vs), shade);
            }
        }
        return;
    }
    const GameDef &d = game_def(g);
    static const ImVec4 tints[G_ALL] = { ImVec4(0.20f, 0.30f, 0.42f, 1), ImVec4(0.42f, 0.30f, 0.16f, 1), ImVec4(0.40f, 0.12f, 0.10f, 1),
                                         ImVec4(0.26f, 0.30f, 0.24f, 1), ImVec4(0.30f, 0.26f, 0.34f, 1) };
    ImVec4 t = tints[g];
    auto L = [&](ImVec4 c) { return U(ImVec4(c.x * light, c.y * light, c.z * light, c.w)); };
    ImVec2 b(o.x + w, o.y + h);
    // the case's band across the top (in the case's green) and the cover below it
    float band = h * 0.075f;
    dl->AddRectFilledMultiColor(ImVec2(o.x, o.y + band), b, L(ImVec4(t.x * 0.55f, t.y * 0.55f, t.z * 0.55f, 1)), L(ImVec4(t.x * 0.55f, t.y * 0.55f, t.z * 0.55f, 1)),
                                L(ImVec4(0.03f, 0.03f, 0.035f, 1)), L(ImVec4(0.03f, 0.03f, 0.035f, 1)));
    const char *top = "SMACKDOWN VS. RAW";
    const char *big = d.year;
    const float sTop = h * 0.054f;
    float sBig = h * 0.22f;
    ImVec2 st = F_TITLE->CalcTextSizeA(sTop, FLT_MAX, 0, top);
    float topY = o.y + h * 0.34f;
    dl->AddText(F_TITLE, sTop, ImVec2(o.x + (w - st.x) * 0.5f + h * 0.004f, topY + h * 0.004f), IM_COL32(0, 0, 0, 160), top);
    dl->AddText(F_TITLE, sTop, ImVec2(o.x + (w - st.x) * 0.5f, topY), L(ImVec4(0.90f, 0.88f, 0.84f, 1)), top);
    ImVec2 sb = F_TITLE->CalcTextSizeA(sBig, FLT_MAX, 0, big);
    if (sb.x > w * 0.9f) { sBig *= w * 0.9f / sb.x; sb = F_TITLE->CalcTextSizeA(sBig, FLT_MAX, 0, big); }
    float bigY = topY + st.y * 1.05f;
    dl->AddText(F_TITLE, sBig, ImVec2(o.x + (w - sb.x) * 0.5f + h * 0.006f, bigY + h * 0.006f), IM_COL32(0, 0, 0, 170), big);
    dl->AddText(F_TITLE, sBig, ImVec2(o.x + (w - sb.x) * 0.5f, bigY), L(ImVec4(0.66f, 0.07f, 0.09f, 1)), big);
    // a hazard strip and the year at the foot
    dl->AddLine(ImVec2(o.x, b.y - band), ImVec2(b.x, b.y - band), L(t), h * 0.005f);
    float sy = h * 0.035f;
    ImVec2 ys = F_HEAD->CalcTextSizeA(sy, FLT_MAX, 0, d.year);
    dl->AddText(F_HEAD, sy, ImVec2(b.x - ys.x - w * 0.05f, o.y + h * 0.87f), L(ImVec4(0.7f, 0.7f, 0.68f, 1)), d.year);
    dl->AddText(F_HEAD, sy, ImVec2(o.x + w * 0.05f, o.y + h * 0.87f), L(ImVec4(0.7f, 0.7f, 0.68f, 1)), "PC PORT");
    dl->AddRect(o, b, L(ImVec4(1, 1, 1, 0.08f)), 0, 0, h * 0.003f);
}

void draw_box(App &a, int g, ImVec2 center, float H, float yawDeg, float light, bool reflection)
{
    ImDrawList *dl = ImGui::GetWindowDrawList();
    Proj p;
    p.c = center; p.H = H; p.yaw = yawDeg * 3.14159265f / 180.0f; p.f = H * 2.6f;
    float w = H * kCoverAspect;
    // the flat drawing is made off to one side at the box's own size (the carry moves it into place)
    p.flat0 = ImVec2(center.x - w * 0.5f, center.y - H * 0.5f);
    p.flatSize = ImVec2(w, H);

    // reflection on the floor first (under everything)
    if (reflection) {
        int v0 = dl->VtxBuffer.Size;
        draw_cover_flat(a, dl, g, p.flat0, w, H, light * 0.5f);
        carry(dl, v0, p, 0, true, 0.0f, 0.28f);
    }
    // the spine: on whichever side faces the viewer
    bool rightSide = p.yaw < 0;   // turned left: its right edge comes forward and the right spine shows
    if (fabsf(p.yaw) > 0.02f) {
        float u = rightSide ? 0.5f : -0.5f;
        ImVec2 q0 = p.map(u, -0.5f, 0), q1 = p.map(u, -0.5f, kDepth), q2 = p.map(u, 0.5f, kDepth), q3 = p.map(u, 0.5f, 0);
        ImU32 sc = U(ImVec4(0.06f * light, 0.07f * light, 0.06f * light, 1));
        dl->AddQuadFilled(q0, q1, q2, q3, sc);
        // the green band runs round the spine too
        ImVec2 b0 = p.map(u, -0.5f, 0), b1 = p.map(u, -0.5f, kDepth), b2 = p.map(u, -0.425f, kDepth), b3 = p.map(u, -0.425f, 0);
        dl->AddQuadFilled(b0, b1, b2, b3, U(ImVec4(0.22f * light, 0.48f * light, 0.10f * light, 1)));
        dl->AddLine(q0, q3, U(ImVec4(1, 1, 1, 0.12f * light)), S(1));
    }
    // the cover
    int v0 = dl->VtxBuffer.Size;
    draw_cover_flat(a, dl, g, p.flat0, w, H, light);
    carry(dl, v0, p, 0, false, 1, 1);
    // a sheen across the plastic sleeve
    ImVec2 s0 = p.map(-0.5f, -0.5f, 0), s1 = p.map(0.5f, -0.5f, 0), s2 = p.map(0.5f, 0.5f, 0), s3 = p.map(-0.5f, 0.5f, 0);
    (void)s2;
    dl->AddQuadFilled(s0, ImVec2(s0.x + (s1.x - s0.x) * 0.45f, s0.y + (s1.y - s0.y) * 0.45f),
                      ImVec2(s3.x + (s1.x - s0.x) * 0.15f, s3.y), s3, IM_COL32(255, 255, 255, (int)(10 * light)));
}

// ---- the carousel ----------------------------------------------------------------------------------------------------
// The carousel works in slots of the library (the added games in release order, library_games); a.front stays a game
// index, a.carPos is a slot position in the library.
std::vector<int> library_games(const App &a)
{
    std::vector<int> v;
    for (int s = 0; s < G_ALL; s++)
        v.push_back(game_at_slot(s));
    return v;
}

int library_slot(const App &a, int g)
{
    const std::vector<int> v = library_games(a);
    for (size_t i = 0; i < v.size(); i++) if (v[i] == g) return (int)i;
    return -1;
}

static float wrap_d(float d, int count)   // -count/2 .. count/2
{
    const float n = (float)std::max(1, count), half = n * 0.5f;
    while (d > half) d -= n;
    while (d < -half) d += n;
    return d;
}

static void turn(App &a, int dir)
{
    const std::vector<int> lib = library_games(a);
    const int n = (int)lib.size();
    if (n == 0) return;
    const int s = std::max(0, library_slot(a, a.front));
    a.front = lib[((s + dir) % n + n) % n];
    a.ini.seti("Front", "Box", a.front);
}

// 0.4.6 (Shagg 5 Nov 18:07): a longer explanation of a drawn line shows when the mouse rests on it
static void hover_tip(ImVec2 p0, ImVec2 p1, const char *text)
{
    if (!ImGui::IsWindowHovered() || !ImGui::IsMouseHoveringRect(p0, p1) || ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId)) return;
    ImGui::SetNextWindowSizeConstraints(ImVec2(0, 0), ImVec2(S(460), FLT_MAX));
    ImGui::BeginTooltip();
    ImGui::PushTextWrapPos(S(440));
    ImGui::TextUnformatted(text);
    ImGui::PopTextWrapPos();
    ImGui::EndTooltip();
}

// 0.1.5: as medidas do desenho aprovado, em pixels de uma janela de 1280 de largura (S() conta em unidades do COGBox:
// a janela inicial tem 1640).
static float PX(float v) { return S(v * 1640.0f / 1280.0f); }

// ---- 0.1.2: o canto da biblioteca - o simbolo da WWE e o nome no estilo do logo do SmackDown vs. Raw -------------------
// O simbolo vem de src/gen/wwe_logo.h (tools/make_wwe_logo.py: Wikimedia Commons "File:WWE official logo.svg",
// {{PD-textlogo}}; marca registrada da WWE - LEGAL.md). O nome e desenhado pela Colecao com a fonte do titulo (Anton):
// SMACKDOWN em azul cromado, VS num selo, RAW em vermelho, inclinados e com contorno escuro, como nas capas; nenhuma
// imagem do logo do jogo e usada.
#include "gen/wwe_logo.h"
static SDL_Texture *wwe_logo_texture(SDL_Renderer *ren)
{
    if (g_wweLogo && g_wweLogoRen == ren) return g_wweLogo;
    if (g_wweLogo) SDL_DestroyTexture(g_wweLogo);
    g_wweLogo = nullptr;
    g_wweLogoRen = ren;
    int w = 0, h = 0, n = 0;
    unsigned char *px = stbi_load_from_memory(wwe_logo_png, (int)sizeof wwe_logo_png, &w, &h, &n, 4);
    if (!px) return nullptr;
    g_wweLogo = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, w, h);
    if (g_wweLogo) {
        SDL_UpdateTexture(g_wweLogo, nullptr, px, w * 4);
        SDL_SetTextureBlendMode(g_wweLogo, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(g_wweLogo, SDL_SCALEMODE_LINEAR);
    }
    stbi_image_free(px);
    return g_wweLogo;
}

// Uma palavra do nome: contorno escuro, degrade de cima para baixo e inclinada para a direita. Devolve a largura.
static float wordmark_word(ImDrawList *dl, ImFont *f, float fs, ImVec2 p, const char *t, ImU32 top, ImU32 bottom, bool draw)
{
    const ImVec2 ts = f->CalcTextSizeA(fs, FLT_MAX, 0, t);
    const float slant = 0.16f;
    if (!draw) return ts.x + ts.y * slant;
    const int v0 = dl->VtxBuffer.Size;
    const float o = std::max(1.0f, fs * 0.055f);
    for (int dx = -1; dx <= 1; dx++)
        for (int dy = -1; dy <= 1; dy++)
            if (dx || dy) dl->AddText(f, fs, ImVec2(p.x + dx * o, p.y + dy * o), IM_COL32(8, 8, 14, 235), t);
    dl->AddText(f, fs, ImVec2(p.x + o * 0.9f, p.y + o * 1.8f), IM_COL32(0, 0, 0, 150), t);   // sombra
    const int v1 = dl->VtxBuffer.Size;
    dl->AddText(f, fs, p, IM_COL32_WHITE, t);
    const int v2 = dl->VtxBuffer.Size;
    ImGui::ShadeVertsLinearColorGradientKeepAlpha(dl, v1, v2, ImVec2(p.x, p.y + ts.y * 0.18f), ImVec2(p.x, p.y + ts.y * 0.85f), top, bottom);
    const float base = p.y + ts.y;
    for (int i = v0; i < v2; i++) dl->VtxBuffer[i].pos.x += (base - dl->VtxBuffer[i].pos.y) * slant;
    return ts.x + ts.y * slant;
}

// O canto inteiro a partir de o: o simbolo e, ao lado, SMACKDOWN VS. RAW com COLLECTION espacado embaixo (0.1.5).
// Devolve a largura (draw=false so mede).
static float brand_draw(App &a, ImDrawList *dl, ImVec2 o, float h, bool draw)
{
    float x = o.x;
    const float lw = h * (float)wwe_logo_w / (float)wwe_logo_h;
    if (draw) {
        if (SDL_Texture *t = wwe_logo_texture(a.ren))
            dl->AddImage((ImTextureID)(intptr_t)t, ImVec2(x, o.y), ImVec2(x + lw, o.y + h));
    }
    x += lw + h * 0.24f;
    const float left = x, fs = h * 0.85f, ty = o.y - h * 0.15f;
    x += wordmark_word(dl, F_TITLE, fs, ImVec2(x, ty), "SMACKDOWN", IM_COL32(140, 184, 255, 255), IM_COL32(48, 112, 240, 255), draw) + h * 0.06f;
    const float vs = fs * 0.62f;
    x += wordmark_word(dl, F_TITLE, vs, ImVec2(x, ty + (fs - vs) * 0.78f), "VS.", IM_COL32(255, 255, 255, 255), IM_COL32(214, 220, 232, 255), draw) + h * 0.06f;
    x += wordmark_word(dl, F_TITLE, fs, ImVec2(x, ty), "RAW", IM_COL32(255, 104, 112, 255), IM_COL32(222, 28, 52, 255), draw);
    if (draw) {   // COLLECTION: as letras repartidas pela largura do nome
        const char *word = "COLLECTION";
        const float cs = h * 0.35f, step = (x - left - h * 0.36f) / 9.0f;
        for (int i = 0; word[i]; i++) {
            const char one[2] = { word[i], 0 };
            dl->AddText(F_HEAD, cs, ImVec2(left + step * i + S(1), o.y + h * 0.66f + S(1)), IM_COL32(0, 0, 0, 170), one);
            dl->AddText(F_HEAD, cs, ImVec2(left + step * i, o.y + h * 0.66f), IM_COL32(207, 214, 230, 255), one);
        }
    }
    return x - o.x;
}

static void draw_ring(ImDrawList *dl, ImVec2 center, float scale)
{
    auto point = [&](float x, float y) { return ImVec2(center.x + x * scale, center.y + y * scale); };
    for (int rope = -1; rope <= 1; ++rope)
        dl->AddLine(point(-16, rope * 4), point(16, rope * 4), U(col::redHi), 1.5f * scale);
    for (int post : {-1, 1})
        dl->AddLine(point(post * 16, -7), point(post * 16, 10), U(col::text), 2.f * scale);
}

// No game added yet: a short welcome in place of the carousel, with the way to add one
static void empty_draw(App &a, ImVec2 size, bool nav)
{
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const float cx = size.x * 0.5f, wrap = std::min(size.x - S(120), S(720));
    float y = size.y * 0.30f;
    draw_ring(dl, ImVec2(cx, y), S(2));
    y += S(54);
    auto centred = [&](ImFont *f, float fs, ImVec4 c, const char *t) {
        ImVec2 ts = f->CalcTextSizeA(fs, FLT_MAX, wrap, t);
        dl->AddText(f, fs, ImVec2(cx - ts.x * 0.5f, y), U(c), t, nullptr, wrap);
        y += ts.y;
    };
    centred(F_HEAD, FS(F_HEAD) * 1.25f, col::text, tr("Sua biblioteca está vazia"));
    y += S(8);
    // 0.4.6 (Shagg 4 Nov): short; drag and drop first (ADD A GAME below opens the same import, for controllers)
    centred(F_BODY, FS(F_BODY), col::amber, tr("Arraste a mídia para identificar o jogo ou uma imagem para trocar a capa selecionada."));
    y += S(4);
    {   // 0.4.6: one short line; the cloud-folder advice is its tooltip
        const float y0 = y;
        centred(F_BODY, FS(F_BODY), col::dim, "Associe sua instalação local para jogar.");
        hover_tip(ImVec2(cx - wrap * 0.5f, y0), ImVec2(cx + wrap * 0.5f, y),
                  "Use uma pasta local fora da sincronização em nuvem.");
    }
    y += S(22);
    const float bw = T(180), bh = T(36);
    ImGui::SetCursorScreenPos(ImVec2(cx - bw * 0.5f, y));
    const bool busy = a.job.state.load() == 1;
    (void)bw; (void)bh; (void)busy; (void)nav;   // 0.4.6 (Shagg 5 Nov): drag and drop only
    {   // proton049 / 0.6.1: where dragging doesn't work (Steam Deck Game Mode, some Linux desktops): pick, paste or search
        ImGui::SetCursorScreenPos(ImVec2(cx - linux_copy_buttons_width(a) * 0.5f, y));
        linux_copy_buttons(a);
    }
}

static std::string last_played_text(int64_t t)
{
    if (t <= 0) return "";
    int64_t ago = unix_now() - t;
    if (ago < 3600) return "jogado agora há pouco";
    if (ago < 86400) return "jogado hoje";
    if (ago < 2 * 86400) return "jogado ontem";
    char b[64];
    snprintf(b, sizeof b, "%s", trf("jogado há {1} dias", { std::to_string((int)(ago / 86400)) }).c_str());
    return b;
}

void backdrop_draw(App &a, ImDrawList *dl, ImVec2 size, int g, float alpha)
{
    const bool hasBackdrop = a.backdrop[g].tex != nullptr;
    const Cover &b = hasBackdrop ? a.backdrop[g] : a.cover[g];
    if (!b.tex || alpha <= 0) return;
    float s = std::max(size.x / b.w, size.y / b.h), w = b.w * s, h = b.h * s;
    ImVec2 p((size.x - w) * 0.5f, (size.y - h) * 0.5f);
    int v = (int)(255 * alpha * (hasBackdrop ? 1.0f : 0.65f));
    dl->AddImage((ImTextureID)(intptr_t)b.tex, p, ImVec2(p.x + w, p.y + h), ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, v));
}

// 0.1.1: "Excluir perfil", adapted from COGBox's profile_delete (front.cpp, 0.6.0): nothing is erased. The profile's
// folder (its saves in the four games) moves to <coleção>\_old-files\deleted-profile-<id>-<data>; the player can move it
// back by hand. The Collection's profiles are named folders (profiles\<id>-player, launcher/main.cpp), so there is no
// renumbering. Only a profile that is not in use is deleted: the active one is switched to the installation data first.
static std::string profile_delete(App &a, const std::string &id, const std::string &active)
{
    if (id.empty() || id == "default") return tr("este perfil não pode ser excluído");
    if (a.run.proc) return tr("feche o jogo antes");
    const std::string from = join(join(exe_dir(), "profiles"), id + "-player");
    if (!dir_exists(from)) return tr("a pasta do perfil não existe mais");
    const std::string old = join(exe_dir(), "_old-files");
    const std::string aside = join(old, "deleted-profile-" + id + "-" + now_stamp());
    if (dir_exists(aside)) return tr("tente de novo em um segundo");
    make_dirs(old);
    if (!MoveFileExW(widen(from).c_str(), widen(aside).c_str(), 0))
        return tr("não foi possível mover a pasta do perfil (algum arquivo dela está aberto?)");
    a.ini.clear_section("Player." + id);   // the name and avatar shown on the plate
    a.ini.save();
    if (id == active) collection_run_action(a, a.front, L"--profile", "Seleção de perfil", "default");
    return {};
}

static float player_plate(App &a, ImDrawList *dl, ImVec2 o, bool nav, const std::string &profile)
{
    const std::string sec = "Player." + (profile.empty() ? std::string("@installation") : profile);
    const std::string key = "Gamertag";
    std::string name = a.ini.get(sec, key);
    const bool unset = name.find_first_not_of(' ') == std::string::npos;
    const std::string shown = unset ? std::string(tr("Definir nome")) : name;
    const float h = PX(38), r = h * 0.5f - PX(5);
    const float nameW = F_BOLD->CalcTextSizeA(FS(F_BOLD), FLT_MAX, 0, shown.c_str()).x;
    const float w = PX(6) + r * 2 + PX(9) + nameW + PX(17);
    ImGui::SetCursorScreenPos(o);
    ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);   // the D-pad keeps turning the carousel
    const bool click = ImGui::InvisibleButton("##playerplate", ImVec2(w, h));
    const bool hov = ImGui::IsItemHovered();
    ImGui::PopItemFlag();
    const bool psel = a.padConnected && a.frontSel == 10;   // 0.4.6: chosen with the D-pad (top row)
    dl->AddRectFilled(o, ImVec2(o.x + w, o.y + h), hov || psel ? IM_COL32(48, 55, 72, 242) : IM_COL32(12, 16, 25, 204), h * 0.5f);
    dl->AddRect(o, ImVec2(o.x + w, o.y + h), U(col::text, psel ? 0.95f : hov ? 0.5f : 0.2f), h * 0.5f, 0, S(psel ? 2.0f : 1.0f));
    // the badge: a dark disc, a crimson ring, the first letter (or a head-and-shoulders mark when no name is set)
    const ImVec2 c(o.x + PX(6) + r, o.y + h * 0.5f);
    dl->AddCircleFilled(c, r, U(ImVec4(0.05f, 0.05f, 0.06f, 1)), 32);
    // 0.4.6: the icon the player chose ([Profile] Icon, player_icon.cpp) in the ring; missing -> the letter as before
    SDL_Texture *icon = nullptr;
    const auto avatar = a.ini.get(sec, "Icon");
    for (int i = 0; i < G_COUNT; ++i)
        if (avatar == game_def(i).key) icon = a.cover[i].tex;
    const std::string letter = unset ? "?" : std::string(1, (char)toupper((unsigned char)name[name.find_first_not_of(' ')]));
    if (icon)
        dl->AddImageRounded((ImTextureID)(intptr_t)icon, ImVec2(c.x - r, c.y - r), ImVec2(c.x + r, c.y + r), ImVec2(0, 0), ImVec2(1, 1),
                            IM_COL32_WHITE, r);
    dl->AddCircle(c, r, U(hov || psel ? col::redHi : col::red), 32, S(2.2f));
    if (icon) {
    } else if (unset) {
        dl->AddCircleFilled(ImVec2(c.x, c.y - r * 0.22f), r * 0.30f, U(col::dim), 20);
        dl->PathArcTo(ImVec2(c.x, c.y + r * 0.62f), r * 0.52f, 3.14159f, 6.28318f, 20);
        dl->PathFillConvex(U(col::dim));
    } else {
        const ImVec2 ts = F_HEAD->CalcTextSizeA(r * 1.4f, FLT_MAX, 0, letter.c_str());
        dl->AddText(F_HEAD, r * 1.4f, ImVec2(c.x - ts.x * 0.5f, c.y - ts.y * 0.5f), U(col::text), letter.c_str());
    }
    dl->AddText(F_BOLD, FS(F_BOLD), ImVec2(c.x + r + PX(9), o.y + (h - FS(F_BOLD)) * 0.5f), U(unset ? col::dim : col::text), shown.c_str());
    const std::string popup = "##playername";
    if (hov && !ImGui::IsPopupOpen(popup.c_str())) hover_tip(o, ImVec2(o.x + w, o.y + h),
        "Editar nome, avatar ou selecionar um perfil da coleção.");

    static char buf[16] = {};
    static int view = 0;
    static char newProfile[49] = {};
    if (click || (nav && (ImGui::IsKeyPressed(ImGuiKey_GamepadBack, false) ||
                          (psel && ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown, false))))) {
        std::snprintf(buf, sizeof buf, "%s", name.c_str());
        view = 0;
        ImGui::OpenPopup(popup.c_str());
    }
    ImGui::SetNextWindowPos(ImVec2(o.x, o.y + h + S(8)), ImGuiCond_Appearing);
    if (ImGui::BeginPopup(popup.c_str(), ImGuiWindowFlags_NoMove)) {
        if (view == 1) {
            ImGui::TextUnformatted("AVATAR DO JOGADOR");
    const float k = T(48), gap = S(6);
    const int per = G_COUNT + 1;
    const float gridW = per * k + (per - 1) * gap + S(16);
    bool picked = false;
    ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4(0, 0, 0, 0));   // 0.5.0: the tiles draw their own red frame
    ImGui::BeginChild("##icongrid", ImVec2(gridW, T(72)), ImGuiChildFlags_NavFlattened);
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const bool appearing = ImGui::IsWindowAppearing();
    auto frame = [&](ImVec2 p, bool chosen) {
        const bool lit = ImGui::IsItemHovered() || ImGui::IsItemFocused();
        if (chosen || lit) dl->AddRect(ImVec2(p.x - S(2), p.y - S(2)), ImVec2(p.x + k + S(2), p.y + k + S(2)),
                                       U(lit ? col::redHi : col::red), S(5), 0, S(chosen ? 3.0f : 2.0f));
    };

            for (int i = 0; i <= G_COUNT; ++i) {
                if (i > 0) ImGui::SameLine(0, gap);
                const std::string id = i == 0 ? "" : game_def(i - 1).key;
                const Cover *cover = i == 0 ? nullptr : &a.cover[i - 1];
                ImGui::PushID(i);
                const ImVec2 p = ImGui::GetCursorScreenPos();
                if (appearing && id == avatar) ImGui::SetKeyboardFocusHere();
                ImGui::BeginDisabled(cover && !cover->tex);
                if (ImGui::InvisibleButton("##pic", ImVec2(k,k), ImGuiButtonFlags_EnableNav)) {
                    a.ini.set(sec, "Icon", id);
                    picked = true;
                }
                if (id == avatar && appearing) ImGui::SetItemDefaultFocus();
                ImGui::EndDisabled();
                if (cover && cover->tex)
                    dl->AddImageRounded((ImTextureID)(intptr_t)cover->tex, p, ImVec2(p.x+k,p.y+k),
                                        ImVec2(0.12f,0.22f), ImVec2(0.88f,0.76f), IM_COL32_WHITE, S(4));
                else dl->AddText(F_BOLD, FS(F_BOLD), ImVec2(p.x+S(12),p.y+S(10)), U(col::text),
                                 cover ? game_def(i-1).key : letter.c_str());
                frame(p, id == avatar);
                ImGui::PopID();
            }
            ImGui::EndChild();
            ImGui::PopStyleColor();
            if (picked) { a.ini.save(); view = 0; }
            if (th_button("VOLTAR", ImVec2(S(140), T(28)), true, F_BOLD)) view = 0;
        } else if (view == 2) {
            ImGui::TextUnformatted("PERFIS E SAVES");
            auto choose = [&](const std::string &label, const std::string &id) {
                if (th_button((label + "###profile-" + id).c_str(), ImVec2(S(300), T(30)), !a.run.proc, F_BOLD)) {
                    collection_run_action(a, a.front, L"--profile", "Seleção de perfil", id);
                    ImGui::CloseCurrentPopup();
                }
            };
            choose("Dados da instalação", "default");
            std::error_code ec;
            const auto dir = std::filesystem::path(widen(join(exe_dir(), "profiles")));
            std::vector<std::string> profiles;
            for (std::filesystem::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
                const auto id = narrow(it->path().filename().wstring());
                if (it->is_directory(ec) && id.size() > 7 && id.substr(id.size()-7) == "-player")
                    profiles.push_back(id.substr(0, id.size()-7));
            }
            std::sort(profiles.begin(), profiles.end());
            // 0.1.1: EXCLUIR beside each profile, then COGBox's second press on a red button (front.cpp 0.6.0)
            static std::string delAsk;
            if (ImGui::IsWindowAppearing()) delAsk.clear();
            ImGui::BeginChild("##profiles", ImVec2(S(318), T(130)));
            for (const auto &id : profiles) {
                const std::string lbl = id + (id == profile ? "  • ativo" : "");
                if (th_button((lbl + "###profile-" + id).c_str(), ImVec2(S(214), T(30)), !a.run.proc, F_BOLD)) {
                    collection_run_action(a, a.front, L"--profile", "Seleção de perfil", id);
                    ImGui::CloseCurrentPopup();
                }
                ImGui::SameLine(0, S(6));
                if (th_button((std::string(tr("EXCLUIR")) + "###profdel-" + id).c_str(), ImVec2(S(84), T(30)), !a.run.proc, F_BOLD))
                    delAsk = id;
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", tr("Exclui este perfil. Pede confirmação antes; os saves vão para a pasta _old-files da coleção."));
            }
            ImGui::EndChild();
            if (!delAsk.empty()) {
                ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + S(318));
                ImGui::TextColored(col::bad, "%s", trf("Excluir o perfil {1}?", { delAsk }).c_str());
                ImGui::TextColored(col::dim, "%s", tr("Os saves deste perfil nos cinco jogos, o nome e o avatar saem da coleção. "
                                                      "Nada é apagado: a pasta do perfil vai para a pasta _old-files da coleção, "
                                                      "de onde pode ser recuperada."));
                if (delAsk == profile)
                    ImGui::TextColored(col::dim, "%s", tr("É o perfil ativo: a coleção volta a usar os dados da instalação."));
                ImGui::PopTextWrapPos();
                if (th_button_red((std::string(tr("EXCLUIR")) + "###profdelyes").c_str(), ImVec2(S(150), T(28)), !a.run.proc, F_BOLD)) {
                    const std::string err = profile_delete(a, delAsk, profile);
                    if (err.empty()) set_message(a, trf("Perfil {1} excluído. A pasta dele está em _old-files.", { delAsk }), false);
                    else set_message(a, std::string(tr("Não foi possível excluir o perfil:")) + " " + err, true);
                    delAsk.clear();
                    ImGui::CloseCurrentPopup();
                }
                ImGui::SameLine(0, S(8));
                if (th_button((std::string(tr("CANCELAR")) + "###profdelno").c_str(), ImVec2(S(150), T(28)), true, F_BOLD)) delAsk.clear();
                ImGui::Spacing();
            }
            ImGui::InputTextWithHint("##novo", "ID do perfil novo", newProfile, sizeof newProfile);
            if (th_button("CRIAR PERFIL", ImVec2(S(160), T(28)), !a.run.proc && newProfile[0], F_BOLD)) {
                collection_run_action(a, a.front, L"--profile", "Seleção de perfil", newProfile);
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine(0,S(8));
            if (th_button("VOLTAR", ImVec2(S(110), T(28)), true, F_BOLD)) view = 0;
        } else {
            ImGui::TextUnformatted("NOME DO JOGADOR");
        auto filter = [](ImGuiInputTextCallbackData *d) -> int {   // Xbox gamertags: letters, digits, spaces
            const ImWchar ch = d->EventChar;
            return (ch < 128 && (std::isalnum(static_cast<int>(ch)) || ch == ' ')) ? 0 : 1;
        };
        // Collection 0.1.1: without COGBox's on-screen controller keyboard (the user's choice); the box takes the keyboard
        if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
        ImGui::SetNextItemWidth(S(260));
        const bool enter = ImGui::InputText("##gamertag", buf, sizeof(buf),
                                            ImGuiInputTextFlags_CallbackCharFilter | ImGuiInputTextFlags_EnterReturnsTrue, filter);
        if (ImGui::IsItemHovered() || ImGui::IsItemActive())   // GitHub #443: the box showed no hover highlight
            ImGui::GetWindowDrawList()->AddRect(ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), U(col::red), S(3), 0, S(1.5f));
        bool save = enter;

            if (th_button("SALVAR NOME", ImVec2(S(140), T(28)), true, F_BOLD)) save = true;
            ImGui::SameLine(0,S(8));
            if (th_button("AVATAR", ImVec2(S(100), T(28)), true, F_BOLD)) view = 1;
            ImGui::SameLine(0,S(8));
            if (th_button("PERFIS", ImVec2(S(100), T(28)), true, F_BOLD)) view = 2;
            if (save) {
                a.ini.set(sec, key, buf);
                a.ini.save();
                ImGui::CloseCurrentPopup();
            }
        }
        ImGui::EndPopup();
    }
    return w;
}

int g_padlogFrontOwn = -1;   // main.cpp sets it each frame
static void pad_log(App &a, bool nav)
{
    static int on = -1;
    if (on < 0) on = getenv("COGBOX_PADLOG") && atoi(getenv("COGBOX_PADLOG")) ? 1 : 0;
    if (!on) return;
    static FILE *f = nullptr;
    if (!f) {
        f = _wfopen((exe_dir_w() + L"\\padlog.txt").c_str(), L"w");
        if (!f) { on = 0; return; }
        fprintf(f, "COGBox %s pad log\n", COGBOX_VERSION);
    }
    ImGuiContext &g = *GImGui;
    ImGuiIO &io = ImGui::GetIO();
    auto kd = [](ImGuiKey k) { return ImGui::IsKeyDown(k) ? 1 : 0; };
    auto kp = [](ImGuiKey k) { return ImGui::IsKeyPressed(k) ? 1 : 0; };
    auto own = [](ImGuiKey k) { return (unsigned)ImGui::GetKeyOwner(k); };
    auto rawd = [&](ImGuiKey k) { return ImGui::GetKeyData(k)->Down ? 1 : 0; };   // ignores ownership
    int sdlN = 0, sdlL = 0, sdlR = 0, sdlX = 0;
    if (SDL_JoystickID *ids = SDL_GetGamepads(&sdlN)) {
        for (int i = 0; i < sdlN; i++)
            if (SDL_Gamepad *gp = SDL_GetGamepadFromID(ids[i])) {
                sdlL |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_LEFT) ? 1 << i : 0;
                sdlR |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) ? 1 << i : 0;
                if (i == 0) sdlX = SDL_GetGamepadAxis(gp, SDL_GAMEPAD_AXIS_LEFTX);
            }
        SDL_free(ids);
    }
    std::string popups;
    for (auto &p : g.OpenPopupStack) { popups += p.Window ? p.Window->Name : "?"; popups += ";"; }
    char line[1024];
    std::snprintf(line, sizeof line,
        "nav=%d modal=%d job=%d popupAny=%d popups=[%s] frontOwn=%d screen=%d zoomTo=%d cfg=%x hasPad=%d padConn=%d lastPad=%d "
        "kbFocus=%d navWin=%s active=%x wantKb=%d | ImGui down L/R/sL/sR=%d%d%d%d raw=%d%d%d%d pressed=%d%d%d%d A=%d LB=%d RB=%d "
        "own L/R=%x/%x | SDL pads=%d dpadL=%x dpadR=%x lx=%d",
        nav, a.modal.open, a.job.state.load(), ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId), popups.c_str(), g_padlogFrontOwn,
        (int)a.screen, (int)a.zoomTo, (unsigned)io.ConfigFlags, (io.BackendFlags & ImGuiBackendFlags_HasGamepad) ? 1 : 0,
        a.padConnected, a.lastPad, SDL_GetKeyboardFocus() ? 1 : 0, g.NavWindow ? g.NavWindow->Name : "-", (unsigned)g.ActiveId,
        io.WantCaptureKeyboard,
        kd(ImGuiKey_GamepadDpadLeft), kd(ImGuiKey_GamepadDpadRight), kd(ImGuiKey_GamepadLStickLeft), kd(ImGuiKey_GamepadLStickRight),
        rawd(ImGuiKey_GamepadDpadLeft), rawd(ImGuiKey_GamepadDpadRight), rawd(ImGuiKey_GamepadLStickLeft), rawd(ImGuiKey_GamepadLStickRight),
        kp(ImGuiKey_GamepadDpadLeft), kp(ImGuiKey_GamepadDpadRight), kp(ImGuiKey_GamepadLStickLeft), kp(ImGuiKey_GamepadLStickRight),
        kd(ImGuiKey_GamepadFaceDown), kd(ImGuiKey_GamepadL1), kd(ImGuiKey_GamepadR1),
        own(ImGuiKey_GamepadDpadLeft), own(ImGuiKey_GamepadDpadRight), sdlN, sdlL, sdlR, sdlX);
    static std::string last;
    const bool held = sdlL || sdlR || rawd(ImGuiKey_GamepadDpadLeft) || rawd(ImGuiKey_GamepadDpadRight) || abs(sdlX) > 8000;
    if (line != last || held) {
        fprintf(f, "%d %.3f %s\n", ImGui::GetFrameCount(), ImGui::GetTime(), line);
        fflush(f);
        last = line;
    }
}

// 0.1.5: a barra de atalhos no pe da janela, com a linha dupla vermelha e azul - a legenda do COGBox (0.4.6), que era so da
// biblioteca, agora tambem nas configuracoes (page.cpp).
float legend_height() { return PX(48); }
void legend_draw(App &a, ImDrawList *dl, ImVec2 size, std::vector<LegendItem> it)
{
        const float top = size.y - legend_height();
        dl->AddRectFilled(ImVec2(0, top), size, IM_COL32(5, 7, 13, 217));
        dl->AddRectFilled(ImVec2(0, top), ImVec2(size.x, top + PX(2)), U(col::redHi));
        dl->AddRectFilled(ImVec2(0, top + PX(3)), ImVec2(size.x, top + PX(5)), IM_COL32(42, 107, 255, 255));
        if (it.empty()) return;
        float fs = FS(F_SMALL);
        const float gap = S(22), pad_x = S(6);
        auto key_text = [&](const LegendItem &x) -> std::string {
            if (x.kind != 0) return x.key;
            if (!strcmp(x.key, "LT+RT")) return std::string(pad_name(a, "LT")) + "+" + pad_name(a, "RT");
            return pad_name(a, x.key);
        };
        float ih = fs * 1.35f;
        auto icon_w = [&](const LegendItem &x) {
            const std::string n = key_text(x);
            const bool face = x.kind == 0 && (!strcmp(x.key, "A") || !strcmp(x.key, "B") || !strcmp(x.key, "X") || !strcmp(x.key, "Y"));
            return face ? ih : F_BOLD->CalcTextSizeA(fs, FLT_MAX, 0, n.c_str()).x + pad_x * 2;
        };
        auto measure = [&] {
            float t = 0;
            for (const LegendItem &x : it) t += icon_w(x) + S(6) + F_SMALL->CalcTextSizeA(fs, FLT_MAX, 0, x.label.c_str()).x + (x.label.empty() ? 0 : gap);
            return t - gap;
        };
        float total = measure();
        // review 0.4.6: a narrow window / long language - a smaller legend that fits instead of running off the edges
        if (total > size.x - S(32)) {
            fs *= std::max(0.6f, (size.x - S(32)) / total);
            ih = fs * 1.35f;
            total = measure();
        }
        float x0 = std::max(S(16), (size.x - total) * 0.5f);
        const float y0 = size.y - (legend_height() - S(6)) * 0.5f - ih * 0.5f;
        for (const LegendItem &x : it) {
            const float w = icon_w(x);
            const ImVec2 c(x0 + w * 0.5f, y0 + ih * 0.5f);
            const bool face = x.kind == 0 && (!strcmp(x.key, "A") || !strcmp(x.key, "B") || !strcmp(x.key, "X") || !strcmp(x.key, "Y"));
            if (face) {
                const float r = ih * 0.5f;
                if (!a.padPs) {   // Xbox: the coloured face button with its letter
                    const ImU32 fill = !strcmp(x.key, "A") ? IM_COL32(80, 170, 60, 255) : !strcmp(x.key, "B") ? IM_COL32(200, 50, 50, 255)
                                     : !strcmp(x.key, "X") ? IM_COL32(40, 110, 200, 255) : IM_COL32(220, 180, 40, 255);
                    dl->AddCircleFilled(c, r, fill, 24);
                    const ImVec2 ts = F_BOLD->CalcTextSizeA(fs, FLT_MAX, 0, x.key);
                    dl->AddText(F_BOLD, fs, ImVec2(c.x - ts.x * 0.5f, c.y - ts.y * 0.5f), IM_COL32(255, 255, 255, 255), x.key);
                } else {          // PlayStation: the shape on a dark button
                    dl->AddCircleFilled(c, r, IM_COL32(40, 40, 46, 255), 24);
                    const float q = r * 0.48f;
                    if (!strcmp(x.key, "A")) {   // cross
                        const ImU32 k = IM_COL32(120, 160, 230, 255);
                        dl->AddLine(ImVec2(c.x - q, c.y - q), ImVec2(c.x + q, c.y + q), k, S(2));
                        dl->AddLine(ImVec2(c.x - q, c.y + q), ImVec2(c.x + q, c.y - q), k, S(2));
                    } else if (!strcmp(x.key, "B")) dl->AddCircle(c, q, IM_COL32(230, 90, 100, 255), 20, S(2));
                    else if (!strcmp(x.key, "X")) dl->AddRect(ImVec2(c.x - q, c.y - q), ImVec2(c.x + q, c.y + q), IM_COL32(220, 120, 200, 255), 0, 0, S(2));
                    else dl->AddTriangle(ImVec2(c.x, c.y - q), ImVec2(c.x + q, c.y + q * 0.8f), ImVec2(c.x - q, c.y + q * 0.8f), IM_COL32(60, 200, 170, 255), S(2));
                }
            } else {   // a key cap / shoulder, trigger, stick or menu button: its name in a rounded box
                const std::string ns = key_text(x);
                const char *n = ns.c_str();
                dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x0 + w, y0 + ih), IM_COL32(48, 48, 54, 255), S(4));
                dl->AddRect(ImVec2(x0, y0), ImVec2(x0 + w, y0 + ih), IM_COL32(110, 110, 118, 255), S(4), 0, S(1));
                const ImVec2 ts = F_BOLD->CalcTextSizeA(fs, FLT_MAX, 0, n);
                dl->AddText(F_BOLD, fs, ImVec2(c.x - ts.x * 0.5f, c.y - ts.y * 0.5f), IM_COL32(235, 235, 235, 255), n);
            }
            x0 += w + S(6);
            const ImVec2 ls = F_SMALL->CalcTextSizeA(fs, FLT_MAX, 0, x.label.c_str());
            dl->AddText(F_SMALL, fs, ImVec2(x0, y0 + (ih - ls.y) * 0.5f), U(col::dim), x.label.c_str());
            x0 += x.label.empty() ? 0 : ls.x + gap;
        }
}

void front_draw(App &a, ImVec2 size)
{
    ImDrawList *dl = ImGui::GetWindowDrawList();
    ImGuiIO &io = ImGui::GetIO();
    double now = ImGui::GetTime();
    // input: arrows / D-pad / stick / wheel turn it (not while a box or menu has the keyboard)
    bool nav = !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId) && !a.modal.open && a.job.state.load() != 1 &&
               a.zoomTo == SCR_FRONT;   // not while zooming into a page
    std::string portLatest;
    int portState = 0, portPct = 0;
    const int portOffer = port_update_offer(a, a.front, &portLatest, &portState, &portPct);
    float plateRight = 0;
    pad_log(a, nav);   // COGBOX_PADLOG=1 (0.4.6 pad diagnostic)
    if (nav) {
        // Shagg 21:44: the D-pad (and left stick, arrow keys, mouse wheel, a click on a side box) turns the carousel; LB / RB
        // choose between Play, Settings and the Achievements side button under the box (a.frontSel), A presses the chosen one
        // 0.4.6 (Shagg 6 Nov): D-pad / stick up goes to the top row (PLAYER, MUSIC, UPDATE ART, EXIT = frontSel 10-13; UPDATE TO = 14, #445),
        // where left / right (and LB / RB) move along it; down goes back to the buttons under the box
        const bool left = ImGui::IsKeyPressed(ImGuiKey_LeftArrow) || ImGui::IsKeyPressed(ImGuiKey_GamepadDpadLeft) || ImGui::IsKeyPressed(ImGuiKey_GamepadLStickLeft);
        const bool right = ImGui::IsKeyPressed(ImGuiKey_RightArrow) || ImGui::IsKeyPressed(ImGuiKey_GamepadDpadRight) || ImGui::IsKeyPressed(ImGuiKey_GamepadLStickRight);
        const bool up = ImGui::IsKeyPressed(ImGuiKey_GamepadDpadUp, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadLStickUp, false);
        const bool down = ImGui::IsKeyPressed(ImGuiKey_GamepadDpadDown, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadLStickDown, false);
        // #445 (COGBox 0.6.9): o botao vermelho ATUALIZAR PARA e o frontSel 14, entre JOGADOR e MUSICA (o lugar dele na tela)
        const bool updateItem = !collection_update_newer().empty();
        // 0.1.3: o botao vermelho dos ports e o frontSel 15, a esquerda do da colecao
        const bool portItem = portOffer >= 0;
        auto topStep = [&](int dir) {
            std::vector<int> row{ 10 };
            if (portItem) row.push_back(15);
            if (updateItem) row.push_back(14);
            row.push_back(11); row.push_back(12); row.push_back(13);
            size_t i = 0; while (i < row.size() && row[i] != a.frontSel) ++i;
            if (i == row.size()) i = 0;
            const int j = std::max(0, std::min(int(row.size()) - 1, int(i) + dir));
            a.frontSel = row[j];
        };
        if (a.frontSel >= 10) {
            // na tela, da esquerda para a direita: JOGADOR (10), ATUALIZAR PARA (14), MUSICA (11), BAIXAR CAPAS (12), SAIR (13)
            if ((!updateItem && a.frontSel == 14) || (!portItem && a.frontSel == 15)) a.frontSel = 10;
            if (left || ImGui::IsKeyPressed(ImGuiKey_GamepadL1, false)) topStep(-1);
            if (right || ImGui::IsKeyPressed(ImGuiKey_GamepadR1, false)) topStep(1);
            if (down) a.frontSel = 0;
        } else {
            if (left) turn(a, -1);
            if (right) turn(a, 1);
            if (ImGui::IsKeyPressed(ImGuiKey_GamepadL1, false)) a.frontSel = std::max(0, a.frontSel - 1);
            if (ImGui::IsKeyPressed(ImGuiKey_GamepadR1, false)) a.frontSel = std::min(1, a.frontSel + 1);
            if (up) a.frontSel = 10;
        }
        if (ImGui::IsWindowHovered() && io.MouseWheel != 0) turn(a, io.MouseWheel > 0 ? -1 : 1);
    }
    // Shagg 1 Nov: only the added games are on the carousel. When that set changes (a copy added, a drive unplugged),
    // the carousel jumps to the box in front instead of turning through slots that moved.
    const std::vector<int> lib = library_games(a);
    const int nLib = (int)lib.size();
    {
        static unsigned shown = ~0u;
        unsigned mask = 0;
        for (int g : lib) mask |= 1u << g;
        if (nLib > 0 && library_slot(a, a.front) < 0) {
            a.front = lib[0];
            shown = ~0u;
        }
        if (mask != shown) { shown = mask; a.carPos = (float)std::max(0, library_slot(a, a.front)); a.restSince = now; }
    }
    // ease the short way round
    float target = (float)std::max(0, library_slot(a, a.front)), d = wrap_d(target - a.carPos, nLib);
    float step = std::min(1.0f, io.DeltaTime * 9.0f);
    if (fabsf(d) < 0.002f) { if (a.carPos != target) a.restSince = now; a.carPos = target; }
    else a.carPos += d * step;
    a.carPos = fmodf(a.carPos + std::max(1, nLib), (float)std::max(1, nLib));

    // the corner mark
    {
        // 0.1.5: a faixa vermelha, dourada e azul no alto da janela
        th_tape(dl, ImVec2(0, 0), size.x, PX(4));
        brand_draw(a, dl, ImVec2(PX(26), PX(20)), PX(44), true);   // 0.1.2: simbolo da WWE + nome no estilo SvR
    }

    {
        static double refreshAt = -1;
        static std::string profile;
        if (now >= refreshAt) {
            Ini settings;
            settings.load(join(exe_dir(), "Collection.ini"));
            profile = settings.get("Launcher", "Profile");
            refreshAt = now + 0.25;
        }
        const float brandWidth = brand_draw(a, dl, ImVec2(PX(26), PX(20)), PX(44), false);
        const float plateX = PX(26 + 28) + brandWidth;
        plateRight = plateX + player_plate(a, dl, ImVec2(plateX, PX(23)), nav, profile);
    }

    if (nLib == 0) empty_draw(a, size, nav);
    else {
        // 0.1.5: o jogo escolhido grande, com moldura dourada, e os outros em fileira a direita dele, na ordem dos anos.
        // Girar move a fileira: quem sai da frente some para a esquerda e entra no fim dela.
        const float legend = legend_height();
        const float rowL = size.x * 0.482f, avail = size.x - rowL - PX(30);
        const int others = std::max(0, nLib - 1);
        const float kSmall = 0.392f, gapBig = PX(26), gapSmall = PX(14);
        const float room = avail - gapBig - gapSmall * std::max(0, others - 1);
        const float H = std::min((size.y - legend - PX(90)) * 0.56f, room / (kCoverAspect * (1.0f + kSmall * others)));
        const float W = H * kCoverAspect, sw = W * kSmall;
        const float cy = PX(84) + (size.y - legend - PX(84)) * 0.44f;
        auto place = [&](float off, float &x, float &hh) {   // o centro e a altura da capa na posicao off (0 = a da frente)
            const float first = rowL + W + gapBig + sw * 0.5f, t = std::min(1.0f, off);
            hh = H * (1.0f + (kSmall - 1.0f) * t);
            x = off <= 1.0f ? rowL + W * 0.5f + (first - rowL - W * 0.5f) * t : first + (off - 1.0f) * (sw + gapSmall);
        };
        auto cover = [&](int g, float off, float alpha, bool click) {
            if (alpha <= 0.01f) return;
            float x, h;
            if (off >= 0) place(off, x, h);
            else { x = rowL + W * 0.5f + off * W * 0.35f; h = H * (1.0f + off * 0.12f); }
            const float ad = std::min(1.0f, fabsf(off));
            const bool ready = a.st[g].ready == R_READY;
            float light = (1.0f - 0.14f * ad) * (ready ? 1.0f : 0.62f);
            const ImVec2 r0(x - h * kCoverAspect * 0.5f, cy - h * 0.5f), r1(x + h * kCoverAspect * 0.5f, cy + h * 0.5f);
            const bool hov = click && nav && ImGui::IsMouseHoveringRect(r0, r1) && ImGui::IsWindowHovered();
            if (hov) light = std::min(1.0f, light * 1.15f + 0.05f);
            const int v0 = dl->VtxBuffer.Size;
            for (int i = 6; i >= 1; i--)   // a sombra
                dl->AddRectFilled(ImVec2(r0.x - PX(2) * i, r0.y - PX(1) * i), ImVec2(r1.x + PX(2) * i, r1.y + PX(3) * i), IM_COL32(0, 0, 0, 22), PX(4) * i);
            draw_box(a, g, ImVec2(x, cy), h, 0, light, false);
            const float gold = std::max(0.0f, 1.0f - ad * 2.0f);
            if (gold > 0) {
                for (int i = 1; i <= 5; i++)
                    dl->AddRect(ImVec2(r0.x - PX(3 + 2.6f * i), r0.y - PX(3 + 2.6f * i)), ImVec2(r1.x + PX(3 + 2.6f * i), r1.y + PX(3 + 2.6f * i)),
                                IM_COL32(240, 191, 76, (int)(gold * (34 - 6 * i))), PX(5 + 2 * i), 0, PX(3));
                dl->AddRect(ImVec2(r0.x - PX(4), r0.y - PX(4)), ImVec2(r1.x + PX(4), r1.y + PX(4)), IM_COL32(240, 191, 76, (int)(255 * gold)), PX(5), 0, PX(3));
            }
            for (int vi = v0; alpha < 0.999f && vi < dl->VtxBuffer.Size; vi++) {
                ImU32 &c32 = dl->VtxBuffer[vi].col;
                c32 = (c32 & 0x00FFFFFF) | ((ImU32)(((c32 >> 24) & 0xFF) * alpha) << 24);
            }
            if (hov && ad > 0.5f && ImGui::IsMouseClicked(0)) {   // uma capa da fileira: gira ate ela
                const int steps = (library_slot(a, g) - library_slot(a, a.front) + nLib) % nLib;
                for (int i = 0; i < steps; i++) turn(a, 1);
            }
            if (hov && ad < 0.1f && ImGui::IsMouseDoubleClicked(0) && ready) play_start(a, g);
        };
        for (int i = nLib - 1; i >= 0; i--) {
            float off = fmodf(library_slot(a, lib[i]) - a.carPos + 2.0f * nLib, (float)nLib);
            if (nLib > 1 && off > nLib - 1.0f) {   // entre o fim da fileira e a frente
                const float t = off - (nLib - 1.0f);
                cover(lib[i], (float)(nLib - 1), 1.0f - t, false);
                cover(lib[i], t - 1.0f, t, false);
            } else cover(lib[i], off, 1.0f, true);
        }

        // under the front box: what the player has, play time, then Play and Settings
        int g = a.front;
        const GameDef &gd = game_def(g);
        GameState &st = a.st[g];
        // 0.1.5: a coluna da esquerda - o ano gigante atras, a etiqueta, o nome com o ano dourado, a situacao e os botoes
        const float lx = PX(64), colW = rowL - PX(40) - lx;
        const std::string full = gd.name;
        const size_t cut = full.find(" vs.");
        const std::string l1 = cut == std::string::npos ? full : full.substr(0, cut);
        const std::string year = gd.year;
        std::string l2 = cut == std::string::npos ? std::string() : full.substr(cut + 1);
        if (l2.size() >= year.size() && l2.compare(l2.size() - year.size(), year.size(), year) == 0) l2.resize(l2.size() - year.size());
        float ns = std::min(PX(96), H * 0.31f);
        ns *= std::min(1.0f, colW / F_TITLE->CalcTextSizeA(ns, FLT_MAX, 0, l1.c_str()).x);
        const float lh = ns * 0.71f;   // (a letra do titulo tem muito espaco em cima e embaixo)
        float y = cy - PX(36) - ns * 1.10f;
        {   // o ano gigante: desenhado pequeno e ampliado, para nao encher o atlas de letras
            const float big = std::min(PX(400), H * 1.27f), base = big * 0.4f;
            const ImVec2 o(PX(18), cy - big * 0.67f);
            const int v0 = dl->VtxBuffer.Size;
            dl->AddText(F_TITLE, base, ImVec2(0, 0), IM_COL32(255, 255, 255, 19), year.c_str());
            for (int i = v0; i < dl->VtxBuffer.Size; i++) {
                ImVec2 &q = dl->VtxBuffer[i].pos;
                q = ImVec2(o.x + q.x * 2.5f + (big - q.y * 2.5f) * 0.2f, o.y + q.y * 2.5f);
            }
        }
        {   // a etiqueta vermelha com o ano
            const float ts = PX(21.5f), th = PX(28), k = th * 0.25f;
            const float tw = F_HEAD->CalcTextSizeA(ts, FLT_MAX, 0, year.c_str()).x + PX(32);
            dl->AddQuadFilled(ImVec2(lx + k, y), ImVec2(lx + tw, y), ImVec2(lx + tw - k, y + th), ImVec2(lx, y + th), U(col::red));
            dl->AddText(F_HEAD, ts, ImVec2(lx + PX(16), y + (th - ts) * 0.5f), U(col::text), year.c_str());
            y += th + PX(8);
        }
        auto bold = [&](ImVec2 p, ImU32 c, const std::string &t) {
            p.y -= ns * 0.16f;
            dl->AddText(F_TITLE, ns, ImVec2(p.x + PX(1), p.y + PX(3)), IM_COL32(0, 0, 0, 170), t.c_str());
            dl->AddText(F_TITLE, ns, p, c, t.c_str());
            return F_TITLE->CalcTextSizeA(ns, FLT_MAX, 0, t.c_str()).x;
        };
        bold(ImVec2(lx, y), U(col::text), l1);
        y += lh;
        bold(ImVec2(lx + bold(ImVec2(lx, y), U(col::text), l2), y), U(col::amber), year);
        y += lh + PX(14);
        std::string line, lineTip;
        switch (st.ready) {
        case R_READY:
            line = "Pronto para jogar";
            if (st.playSeconds > 0) line += "   |   " + trf("{1} de jogo", { human_duration(st.playSeconds) });
            if (st.lastPlayed > 0) line += ", " + last_played_text(st.lastPlayed);
            // Shagg 29 Oct 18:07: an untested game version or title update (or an update made for another disc) still plays,
            // with a warning - unless the player said that exact file works
            // 0.4.6: two words on the line, the advice in its tooltip
            if ((st.xexKnown && !st.xexMatch && !st.xexConfirmed) || (st.useUpdate && st.xexpKnown && !st.xexpMatch && !st.xexpConfirmed)) {
                line += std::string("   |   ") + tr("versão não testada");
                lineTip = "Versão não testada: pode não funcionar como deveria.";
            }
            break;
        case R_NO_COPY: line = g == G_GEARS1 ? "Solte a ISO do jogo aqui: a instalação é feita uma única vez."
                                             : "Solte a ISO do jogo aqui para jogar."; break;
        case R_COPY_MISSING: line = "Sua cópia não está onde estava. O disco está conectado?"; break;
        case R_NEED_UPDATE: line = std::string("Needs ") + gd.updateName + " - add it from your console or its package file"; break;
        // Discord 24 Nov (Norseus: Gears 2 and 3 suddenly "Not in this release" on 0.6.7): all four games ship now, so this
        // means the game's program is missing from its port folder (an antivirus quarantine or a partial unzip)
        case R_NO_PORT: line = "O port não está na pasta ports da coleção. Extraia o pacote de novo."; break;
        }
        {
            const std::string shown = tr(line);   // 0.2.0
            const bool fine = st.ready == R_READY && lineTip.empty();
            const float lead = PX(18), fs = FS(F_BODY), y0 = y;
            th_lamp(dl, ImVec2(lx + PX(5), y + fs * 0.55f), PX(4.5f), st.ready == R_READY ? (lineTip.empty() ? 1 : 2) : 2);
            dl->AddText(F_BODY, fs, ImVec2(lx + lead, y), U(fine ? col::text : col::amber), shown.c_str(), nullptr, colW - lead);
            const ImVec2 ls = F_BODY->CalcTextSizeA(fs, FLT_MAX, colW - lead, shown.c_str());
            y += ls.y + PX(16);
            if (!lineTip.empty()) hover_tip(ImVec2(lx, y0), ImVec2(lx + lead + ls.x, y), tr(lineTip.c_str()));
        }

        const float bh = PX(50), gap = PX(4);
        bool running = a.run.proc != nullptr, busy = a.job.state.load() == 1;
        // the controller's choice shows only while a controller is connected; A presses it
        bool sel0 = a.padConnected && a.frontSel == 0, sel1 = a.padConnected && a.frontSel == 1;
        const bool padA = nav && a.padConnected && ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown, false);
        // Collection: the first button grows to its label ("SOLTE SUA COPIA AQUI" is longer than COGBox's labels)
        const char *dropLabel = "SOLTE SUA CÓPIA AQUI";
        auto wide = [&](const char *t) { return F_HEAD->CalcTextSizeA(FS(F_HEAD), FLT_MAX, 0, tr(t)).x + PX(68); };
        const float bw = std::max(PX(124), wide(running ? "EM EXECUÇÃO" : "JOGAR")), bw0 = wide(dropLabel), bw1 = wide("CONFIGURAÇÕES");
        // 0.1.5: L1 / R1 (LB / RB) dos dois lados dos botoes que eles escolhem; sem controle, nao aparecem
        const float kh = PX(26), kl = a.padConnected ? th_pad_key(dl, ImVec2(0, 0), kh, pad_name(a, "LB"), false) + PX(6) : 0;
        if (lx + kl * 2 + bw0 + bw1 > rowL - PX(12)) y = std::max(y, cy + H * 0.5f + PX(16));   // janela estreita: abaixo da capa
        if (a.padConnected) th_pad_key(dl, ImVec2(lx + (kl - PX(6)) * 0.5f, y + bh * 0.5f), kh, pad_name(a, "LB"));
        const float bx = lx + kl;
        ImGui::SetCursorScreenPos(ImVec2(bx, y));
        if (st.ready == R_READY) {
            // A presses the choice LB / RB made (a.frontSel); Enter plays
            if (th_button_red(running ? "EM EXECUÇÃO" : "JOGAR", ImVec2(bw, bh), !running && !busy, F_HEAD, sel0) ||
                (nav && !running && !busy && (ImGui::IsKeyPressed(ImGuiKey_Enter, false) || (padA && a.frontSel == 0))))
                play_start(a, g);
        } else if (st.ready != R_NO_PORT) {
            // 0.4.6 (Shagg 5 Nov): drag and drop is the only way to add a copy, update or DLC
            th_button_red(dropLabel, ImVec2(bw0, bh), false, F_HEAD, sel0);
        } else {
            th_button_red("JOGAR", ImVec2(bw, bh), false, F_HEAD, sel0);
        }
        ImGui::SameLine(0, gap);
        if (th_button("CONFIGURAÇÕES", ImVec2(bw1, bh), true, F_HEAD, sel1) ||
            (nav && (ImGui::IsKeyPressed(ImGuiKey_Tab, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceLeft, false) || (padA && a.frontSel == 1)))) {
            a.page = g; a.zoomTo = SCR_PAGE; a.zoomStart = now; a.tab = 0; a.barSel = -1;
        }
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) ImGui::SetTooltip("%s", tr("Abre as configurações deste jogo."));
        if (a.padConnected) {
            const float kw = th_pad_key(dl, ImVec2(0, 0), kh, pad_name(a, "RB"), false);
            th_pad_key(dl, ImVec2(ImGui::GetItemRectMax().x + PX(6) + kw * 0.5f, y + bh * 0.5f), kh, pad_name(a, "RB"));
        }
        // Shagg 1 Nov: the drop tip, under the buttons (and the folder button when it shows)
        {
            // 0.4.6: the empty screen's short line; the full list of what can be dropped is its tooltip
            const std::string tip = tr("Arraste a mídia para identificar o jogo ou uma imagem para trocar a capa selecionada.");
            const float ty = y + bh + PX(22);
            const ImVec2 ts = F_SMALL->CalcTextSizeA(FS(F_SMALL), FLT_MAX, colW, tip.c_str());
            if (ty + ts.y <= size.y - legend_height() - PX(48)) {   // (janela baixa: nao encosta no credito do canto)
                dl->AddText(F_SMALL, FS(F_SMALL), ImVec2(lx, ty), U(col::dim), tip.c_str(), nullptr, colW);
                hover_tip(ImVec2(lx, ty), ImVec2(lx + ts.x, ty + ts.y),
                          "Aceita ISO, Games on Demand e pastas de mídia extraída.");
            }
        }
    }   // the carousel (nLib > 0)

    // 0.4.6 (Shagg 4 Nov): one toolbar, top right, right to left: EXIT, box art, ADD GAME, MUSIC - the launcher's own
    // actions together (EXIT was alone at the bottom left); the same keys / pad buttons as before
    {
        const float bh = PX(32), gap = PX(9);
        float y = PX(26);
        float right = size.x - S(24);
        auto place = [&](float w) { right -= w; ImGui::SetCursorScreenPos(ImVec2(right, y)); const float x = right; right -= gap; return x; };
        // EXIT (asks first, like Esc / Start; to-do 21)
        {
            const std::string lbl = tr("SAIR");
            ImVec2 es(F_BOLD->CalcTextSizeA(FS(F_BOLD), FLT_MAX, 0, lbl.c_str()).x + S(36), bh);
            place(es.x);
            ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);   // the D-pad keeps turning the carousel
            const bool can = !a.run.proc && !a.modal.open && a.job.state.load() != 1;
            if ((th_button_pill((lbl + "##frontexit").c_str(), es, can, F_BOLD, a.padConnected && a.frontSel == 13) ||
                 (nav && a.padConnected && a.frontSel == 13 && ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown, false))) && can)
                ask_quit(a);
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled | ImGuiHoveredFlags_DelayNormal))
                ImGui::SetTooltip("%s", a.run.proc ? tr("Feche o jogo primeiro.") : tr("Fecha o launcher."));
            ImGui::PopItemFlag();
        }
        {
            const char *label = tr("BAIXAR CAPAS");
            ImVec2 bs(F_BOLD->CalcTextSizeA(FS(F_BOLD), FLT_MAX, 0, label).x + S(36), bh);
            place(bs.x);
            const bool enabled = !a.run.proc && g_artState.load() == 0;
            if (enabled && (th_button_pill(label, bs, true, F_BOLD, a.padConnected && a.frontSel == 12) ||
                (nav && (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceUp, false) ||
                         (a.padConnected && a.frontSel == 12 && ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown, false)))))) {
                collection_download_covers(a);
            } else if (!enabled) {
                th_button_pill(label, bs, false, F_BOLD, false);
            }
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal))
                ImGui::SetTooltip("%s", tr("Baixa a capa e o fundo do jogo escolhido, depois que a ISO dele foi adicionada. "
                                  "Nada é baixado sozinho. Artes somente leitura e fundos PNG seus não são substituídos."));
        }
        // COGBox (Shagg 1 Nov): MUSIC liga / desliga a musica da biblioteca (music.cpp); M e R3 tambem. Na Colecao a musica
        // vem so da copia do jogo (ISO): sem ela o botao ainda alterna LIGADA / DESLIGADA, mas nada toca (pedido do usuario).
        {
            const bool any = music_any_source(a);
            const char *ml = music_on(a) ? "MÚSICA: LIGADA" : "MÚSICA: DESLIGADA";
            ImVec2 ms(F_BOLD->CalcTextSizeA(FS(F_BOLD), FLT_MAX, 0, ml).x + S(36), bh);
            place(ms.x);
            const bool key = !ImGui::GetIO().WantTextInput && !a.modal.open && !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId) &&
                             ImGui::IsKeyPressed(ImGuiKey_M, false);
            if (th_button_pill(ml, ms, true, F_BOLD, a.padConnected && a.frontSel == 11) || (nav && ImGui::IsKeyPressed(ImGuiKey_GamepadR3, false)) ||
                (nav && a.padConnected && a.frontSel == 11 && ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown, false)) || key)
                music_set_on(a, !music_on(a));
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal))
                ImGui::SetTooltip("%s", tr(any ? "Liga e desliga a música do menu do jogo escolhido, lida da sua cópia (ISO) do jogo, "
                                                 "como no COGBox. A tecla M também liga e desliga."
                                               : "Liga e desliga a música do menu dos jogos. A música só toca depois que você adicionar "
                                                 "a cópia (ISO) do jogo; até lá o botão não toca nada. A tecla M também liga e desliga."));
        }
        // COGBox #445 (0.6.9): uma versao nova da colecao publicada - ATUALIZAR PARA <versao>, vermelho, a esquerda de MUSICA;
        // um clique baixa, confere e instala (a colecao fecha e abre de novo sozinha). WWE_SHOW_UPDATE=<versao>: so o teste.
        {
            const std::string newer = collection_update_newer();
            if (!newer.empty()) {
                int pct = 0;
                std::string uerr;
                const int us = collection_update_state(&pct, &uerr);
                const std::string lbl = us == 1 ? std::string(tr("BAIXANDO")) + " " + std::to_string(pct) + "%"
                                      : us == 2 ? std::string(tr("INSTALANDO")) + "..."
                                                : std::string(tr("ATUALIZAR PARA")) + " " + newer;
                ImVec2 ub(F_BOLD->CalcTextSizeA(FS(F_BOLD), FLT_MAX, 0, lbl.c_str()).x + S(36), bh);
                place(ub.x);
                const bool idle = us != 1 && us != 2 && !port_updating();
                const bool usel = a.padConnected && a.frontSel == 14;
                const bool padPress = nav && usel && ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown, false);
                if ((th_button_pill((lbl + "##colupdate").c_str(), ub, idle, F_BOLD, usel, true) || padPress) && idle) {
                    if (a.run.proc) set_message(a, "Feche o jogo primeiro, depois atualize.", true);
                    else if (getenv("WWE_SHOW_UPDATE")) set_message(a, "Teste: nenhuma versão nova publicada.", false);
                    else { collection_update_start(); set_message(a, "Atualizando a coleção. Ela fecha e abre de novo sozinha.", false); }
                }
                if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled | ImGuiHoveredFlags_DelayNormal))
                    ImGui::SetTooltip("%s", trf("A versão {1} da coleção foi lançada. Clique para baixar e instalar: a coleção fecha e "
                                                "abre de novo sozinha. Saves, perfis, configurações, capas e ISOs ficam.", { newer }).c_str());
            }
        }
        // 0.1.3: o mesmo botao para os ports - ATUALIZAR PORT <ano> PARA <versao>. A instalacao e a da aba Conteudo
        // (port_install_start). Sem espaco ao lado da placa do jogador, ele desce para uma segunda linha.
        if (portOffer >= 0) {
            const std::string year = game_def(portOffer).key;
            const std::string lbl = portState == 1 && portOffer != G_GEARS1 ? trf("BAIXANDO PORT {1}: {2}%", { year, std::to_string(portPct) })
                                  : portState ? trf("INSTALANDO PORT {1}...", { year })
                                              : trf("ATUALIZAR PORT {1} PARA {2}", { year, portLatest });
            ImVec2 pb(F_BOLD->CalcTextSizeA(FS(F_BOLD), FLT_MAX, 0, lbl.c_str()).x + S(36), bh);
            if (right - pb.x < plateRight + gap) { right = size.x - S(24); y += bh + gap; }
            place(pb.x);
            const int cus = collection_update_state(nullptr, nullptr);
            const bool idle = !portState && cus != 1 && cus != 2;
            const bool psel = a.padConnected && a.frontSel == 15;
            const bool padPress = nav && psel && ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown, false);
            if ((th_button_pill((lbl + "##portupdate").c_str(), pb, idle, F_BOLD, psel, true) || padPress) && idle) {
                if (a.run.proc) set_message(a, "Feche o jogo primeiro, depois atualize.", true);
                else port_update_start(portOffer);
            }
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled | ImGuiHoveredFlags_DelayNormal))
                ImGui::SetTooltip("%s", trf("A versão {1} do port do SvR {2} foi lançada pelo autor dele. Clique para baixar e instalar. "
                                            "ISO, saves, configurações, DLC, mods e músicas ficam.", { portLatest, year }).c_str());
        }
    }
    // L-4: COGBox or a game's files inside a cloud-synced folder (OneDrive, Dropbox, Google Drive, iCloud) - a short
    // amber line, bottom left, with the advice as its tooltip. Checked every few seconds (a copy can be added any time).
    {
        static double checkedAt = -100;
        static bool cloud = false;
        if (now - checkedAt > 5) {
            checkedAt = now;
            auto lower = [](std::string x) { for (char &c : x) c = (char)tolower((unsigned char)c); return x; };
            std::vector<std::string> roots;   // the cloud folders this PC names, then the usual folder names
            for (const char *v : { "OneDrive", "OneDriveConsumer", "OneDriveCommercial" })
                if (const char *e = getenv(v)) if (*e) roots.push_back(lower(e));
            auto in_cloud = [&](const std::string &path) {
                if (path.empty()) return false;
                const std::string l = lower(path) + "\\";
                for (const std::string &r : roots) if (l.rfind(r + "\\", 0) == 0) return true;
                for (const char *m : { "\\onedrive\\", "\\onedrive - ", "\\dropbox\\", "\\google drive\\", "\\my drive\\",
                                       "\\icloud drive\\", "\\iclouddrive\\" })
                    if (l.find(m) != std::string::npos) return true;
                return false;
            };
            cloud = in_cloud(exe_dir());
            for (int g = 0; g < G_ALL && !cloud; g++) cloud = in_cloud(a.st[g].dataDir) || in_cloud(a.st[g].updateDir);
        }
        if (cloud) {
            const std::string t = tr("Em uma pasta na nuvem");
            const ImVec2 ts = F_BODY->CalcTextSizeA(FS(F_BODY), FLT_MAX, 0, t.c_str());
            const ImVec2 p0(PX(24), size.y - legend_height() - PX(12) - ts.y);
            ImGui::GetWindowDrawList()->AddText(F_BODY, FS(F_BODY), p0, U(col::amber), t.c_str());
            hover_tip(p0, ImVec2(p0.x + ts.x, p0.y + ts.y),
                      "Instale a coleção fora de pastas sincronizadas. O sincronizador pode bloquear arquivos durante o uso.");
        }
    }
    // the hint line - 0.4.6 (Shagg 4 Nov): a short legend with button / key pictures for the device in use (Xbox
    // colours, PlayStation shapes, key caps), only the main actions (no "press", no install text)
    {
        std::vector<LegendItem> it;
        const bool pad = a.padConnected && a.lastPad;
        if (pad) {
            it.push_back({ 0, "D-pad", tr("escolher") });
            it.push_back({ 0, "A", tr("jogar") });
            it.push_back({ 0, "X", tr("configurações") });
            it.push_back({ 0, "Y", tr("capas") });
            it.push_back({ 0, "LT+RT", tr("tela cheia") });   // drawn with the pad's own names (L2+R2 on PlayStation)
            it.push_back({ 0, "Start", tr("sair") });
        } else {
            it.push_back({ 1, "< >", tr("escolher") });
            it.push_back({ 1, "Enter", tr("jogar") });
            it.push_back({ 1, "Tab", tr("configurações") });
            it.push_back({ 1, "F11", tr("tela cheia") });
            it.push_back({ 1, "Esc", tr("sair") });
        }
        legend_draw(a, dl, size, it);
    }
    {   // job 529 (Shagg 21:17): the maker's mark, bottom right, just above the hint line
        const char *mark = tr("Feito por TioItachinho");
        ImVec2 ms = F_BOLD->CalcTextSizeA(FS(F_BOLD), FLT_MAX, 0, mark);
        ImVec2 mp(size.x - ms.x - PX(24), size.y - legend_height() - ms.y - PX(12));   // review 0.4.6: above the legend's button pictures
        ImDrawList *wl = ImGui::GetWindowDrawList();
        wl->AddText(F_BOLD, FS(F_BOLD), ImVec2(mp.x + S(1), mp.y + S(1)), U(col::shadow, 0.8f), mark);
        wl->AddText(F_BOLD, FS(F_BOLD), mp, U(col::dim, 0.85f), mark);
        // 0.2.2 (Shagg): the version, just above the mark - here with the credit for the COGBox interface
        const std::string verText = std::string("v" COLLECTION_VERSION) + " · " + tr("Visual próprio da WWE Collection · código baseado no COGBox de Shagg (MIT)");
        const char *ver = verText.c_str();
        ImVec2 vs = F_SMALL->CalcTextSizeA(FS(F_SMALL), FLT_MAX, 0, ver);
        ImVec2 vp(size.x - vs.x - PX(24), mp.y - vs.y - S(2));
        wl->AddText(F_SMALL, FS(F_SMALL), ImVec2(vp.x + S(1), vp.y + S(1)), U(col::shadow, 0.8f), ver);
        wl->AddText(F_SMALL, FS(F_SMALL), vp, U(col::dim, 0.9f), ver);

    }
}
