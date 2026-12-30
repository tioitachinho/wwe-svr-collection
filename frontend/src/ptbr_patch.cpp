// 0.1.3: ver ptbr_patch.h.
#include "ptbr_patch.h"

#include <windows.h>
#include <bcrypt.h>

#include <algorithm>
#include <cstdlib>
#include <cstring>

#include "miniz/miniz.h"

namespace ptbr {

static uint32_t le32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | uint32_t(p[3]) << 24; }

bool sha256(const Bytes &b, uint8_t out[32])
{
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE h = nullptr;
    bool ok = BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) >= 0 && BCryptCreateHash(alg, &h, nullptr, 0, nullptr, 0, 0) >= 0;
    for (size_t at = 0; ok && at < b.size(); ) {
        const ULONG n = ULONG(std::min<size_t>(b.size() - at, 1u << 24));
        ok = BCryptHashData(h, const_cast<PUCHAR>(b.data() + at), n, 0) >= 0;
        at += n;
    }
    ok = ok && BCryptFinishHash(h, out, 32, 0) >= 0;
    if (h) BCryptDestroyHash(h);
    if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    return ok;
}

void put_varint(Bytes &b, uint64_t v)
{
    while (v >= 0x80) { b.push_back(uint8_t(v) | 0x80); v >>= 7; }
    b.push_back(uint8_t(v));
}

static bool get_varint(const uint8_t *&p, const uint8_t *e, uint64_t &v)
{
    v = 0;
    for (int s = 0; s < 63; s += 7) {
        if (p >= e) return false;
        const uint8_t c = *p++;
        v |= uint64_t(c & 0x7F) << s;
        if (!(c & 0x80)) return true;
    }
    return false;
}

// "BPE ", u32, u32 bytes comprimidos, u32 bytes prontos; depois blocos independentes: tabela de pares, u16 tamanho, dados.
bool bpe_blocks(const uint8_t *d, size_t n, std::vector<Block> &out, size_t &total)
{
    out.clear();
    if (n < 16 || memcmp(d, "BPE ", 4)) return false;
    const size_t packed = le32(d + 8), plain = le32(d + 12);
    if (!packed || !plain || packed > n - 16 || plain > (256u << 20)) return false;
    const size_t end = 16 + packed;
    size_t p = 16, done = 0;
    while (done < plain) {
        Block b;
        b.begin = p;
        uint8_t L[256], R[256] = {};
        for (int i = 0; i < 256; i++) L[i] = uint8_t(i);
        for (int c = 0;;) {
            if (p >= end) return false;
            int k = d[p++];
            if (k > 127) { c += k - 127; k = 0; }
            if (c == 256) break;
            for (int j = 0; j <= k; j++) {
                if (p >= end || c > 255) return false;
                L[c] = d[p++];
                if (L[c] != c) { if (p >= end) return false; R[c] = d[p++]; }
                c++;
            }
            if (c == 256) break;
            if (c > 256) return false;
        }
        if (p + 2 > end) return false;
        const size_t len = d[p] | d[p + 1] << 8;
        p += 2;
        if (p + len > end) return false;
        std::vector<uint8_t> st;
        for (size_t i = 0; i < len; i++) {
            st.push_back(d[p + i]);
            while (!st.empty()) {
                const uint8_t z = st.back();
                st.pop_back();
                if (L[z] == z) b.plain.push_back(z);
                else { st.push_back(R[z]); st.push_back(L[z]); }
                if (st.size() > 4096 || b.plain.size() > plain - done) return false;
            }
        }
        p += len;
        if (b.plain.empty()) return false;
        done += b.plain.size();
        b.end = p;
        out.push_back(std::move(b));
    }
    total = p;
    return done == plain;
}

// O mesmo compressor usado para fazer a tradução (o par mais frequente; no empate, o que aparece primeiro).
Bytes bpe_pack(const Bytes &plain)
{
    Bytes b = plain;
    bool used[256] = {};
    for (uint8_t c : b) used[c] = true;
    std::vector<int> free;
    for (int i = 0; i < 256; i++) if (!used[i]) free.push_back(i);
    int pa[256], pb[256];
    std::fill(pa, pa + 256, -1);
    std::vector<uint32_t> count(65536);
    for (int key : free) {
        std::fill(count.begin(), count.end(), 0);
        for (size_t i = 0; i + 1 < b.size(); i++) count[b[i] << 8 | b[i + 1]]++;
        uint32_t best = 0;
        int pair = -1;
        for (size_t i = 0; i + 1 < b.size(); i++) { const int q = b[i] << 8 | b[i + 1]; if (count[q] > best) { best = count[q]; pair = q; } }
        if (best < 4) break;
        pa[key] = pair >> 8;
        pb[key] = pair & 255;
        size_t w = 0;
        for (size_t i = 0; i < b.size(); )
            if (i + 1 < b.size() && b[i] == pa[key] && b[i + 1] == pb[key]) { b[w++] = uint8_t(key); i += 2; }
            else b[w++] = b[i++];
        b.resize(w);
    }
    Bytes t;
    for (int c = 0; c < 256; ) {
        int n = 1;
        if (pa[c] >= 0) {
            while (c + n < 256 && n < 128 && pa[c + n] >= 0) n++;
            t.push_back(uint8_t(n - 1));
            for (int j = c; j < c + n; j++) { t.push_back(uint8_t(pa[j])); t.push_back(uint8_t(pb[j])); }
            c += n;
        } else {
            while (c + n < 256 && n < 128 && pa[c + n] < 0) n++;
            t.push_back(uint8_t(127 + n));
            c += n;
            if (c < 256) {
                if (pa[c] >= 0) { t.push_back(uint8_t(pa[c])); t.push_back(uint8_t(pb[c])); }
                else t.push_back(uint8_t(c));
                c++;
            }
        }
    }
    t.push_back(uint8_t(b.size()));
    t.push_back(uint8_t(b.size() >> 8));
    t.insert(t.end(), b.begin(), b.end());
    return t;
}

Bytes make_pool(const Bytes &src)
{
    Bytes pool = src;
    std::vector<Block> blocks;
    for (size_t at = 0; at + 16 <= pool.size(); ) {
        const uint8_t *hit = static_cast<const uint8_t *>(memchr(pool.data() + at, 'B', pool.size() - 15 - at));
        if (!hit) break;
        at = size_t(hit - pool.data());
        size_t total = 0;
        if (!memcmp(hit, "BPE ", 4) && bpe_blocks(hit, pool.size() - at, blocks, total)) {
            for (const Block &b : blocks) pool.insert(pool.end(), b.plain.begin(), b.plain.end());
            at += total;
        } else at++;
    }
    return pool;
}

// ---- letreiros. Só contas inteiras: o resultado é o mesmo em qualquer PC (e é conferido por SHA-256).
struct Px { uint8_t r, g, b, a; };
static bool same(const Px &x, const Px &y) { return !memcmp(&x, &y, 4); }
static Px from565(int v) { return { uint8_t((v >> 11) * 255 / 31), uint8_t(((v >> 5) & 63) * 255 / 63), uint8_t((v & 31) * 255 / 31), 255 }; }
static int to565(const Px &c) { return (c.r * 31 + 127) / 255 << 11 | (c.g * 63 + 127) / 255 << 5 | (c.b * 31 + 127) / 255; }
static Px mix(const Px &a, const Px &b) { return { uint8_t((2 * a.r + b.r) / 3), uint8_t((2 * a.g + b.g) / 3), uint8_t((2 * a.b + b.b) / 3), 255 }; }

static void dxt5_read(const uint8_t *d, Px out[16])
{
    int t[8] = { d[0], d[1] };
    for (int i = 1; i < 7; i++) t[i + 1] = d[0] > d[1] ? ((7 - i) * d[0] + i * d[1]) / 7 : i < 5 ? ((5 - i) * d[0] + i * d[1]) / 5 : i == 5 ? 0 : 255;
    uint64_t al = 0;
    for (int i = 0; i < 6; i++) al |= uint64_t(d[2 + i]) << (8 * i);
    const Px a = from565(d[8] | d[9] << 8), b = from565(d[10] | d[11] << 8), c[4] = { a, b, mix(a, b), mix(b, a) };
    const uint32_t ix = le32(d + 12);
    for (int i = 0; i < 16; i++) { out[i] = c[ix >> (2 * i) & 3]; out[i].a = uint8_t(t[al >> (3 * i) & 7]); }
}

static void dxt5_write(const Px in[16], uint8_t *d)
{
    memset(d, 0, 16);
    int hi = 0, lo = 255;
    for (int i = 0; i < 16; i++) { hi = std::max<int>(hi, in[i].a); lo = std::min<int>(lo, in[i].a); }
    d[0] = uint8_t(hi); d[1] = uint8_t(lo);
    if (hi != lo) {
        int t[8] = { hi, lo };
        for (int i = 1; i < 7; i++) t[i + 1] = ((7 - i) * hi + i * lo) / 7;
        uint64_t v = 0;
        for (int k = 0; k < 16; k++) {
            int best = 0;
            for (int z = 1; z < 8; z++) if (abs(t[z] - in[k].a) < abs(t[best] - in[k].a)) best = z;
            v |= uint64_t(best) << (3 * k);
        }
        for (int i = 0; i < 6; i++) d[2 + i] = uint8_t(v >> (8 * i));
    }
    const Px *top = nullptr, *low = nullptr;   // a cor mais clara e a mais escura entre os pontos visíveis
    auto lum = [](const Px &p) { return p.r * 3 + p.g * 6 + p.b; };
    for (int k = 0; k < 16; k++) if (in[k].a > 8) {
        if (!top || lum(in[k]) > lum(*top)) top = &in[k];
        if (!low || lum(in[k]) < lum(*low)) low = &in[k];
    }
    if (!top) return;
    int v0 = to565(*top), v1 = to565(*low);
    if (v0 < v1) std::swap(v0, v1);
    const Px a = from565(v0), b = from565(v1), c[4] = { a, b, mix(a, b), mix(b, a) };
    uint32_t ix = 0;
    if (v0 != v1)
        for (int k = 0; k < 16; k++) {
            int best = 0, dist = 1 << 30;
            for (int z = 0; z < 4; z++) {
                const int r = c[z].r - in[k].r, g = c[z].g - in[k].g, q = c[z].b - in[k].b, n = r * r + g * g + q * q;
                if (n < dist) { dist = n; best = z; }
            }
            ix |= uint32_t(best) << (2 * k);
        }
    d[8] = uint8_t(v0); d[9] = uint8_t(v0 >> 8); d[10] = uint8_t(v1); d[11] = uint8_t(v1 >> 8);
    for (int i = 0; i < 4; i++) d[12 + i] = uint8_t(ix >> (8 * i));
}

// <largura> <altura> <quantas imagens da ISO> <posições no pool>; a primeira é o fundo (nenhuma: fundo transparente). Depois:
// 1 apagar x y l a + RGBA; 2 copiar da imagem j: sx sy l a dx dy, 1 = só onde for mais opaco; 3 esticar a coluna sx em x y l a;
// 4 camada x y l a + planos R, G, B, A; 0 fim.
bool render(const Bytes &pool, const uint8_t *&p, const uint8_t *e, Bytes &dxt)
{
    uint64_t w = 0, h = 0, n = 0;
    if (!get_varint(p, e, w) || !get_varint(p, e, h) || !get_varint(p, e, n) || !w || !h || w > 2048 || h > 2048 || (w | h) & 3 || n > 4) return false;
    const size_t W = size_t(w), H = size_t(h);
    std::vector<uint64_t> at(static_cast<size_t>(n));
    std::vector<std::vector<Px>> src;
    for (uint64_t &o : at) {
        if (!get_varint(p, e, o) || o > pool.size() || W * H > pool.size() - o) return false;
        std::vector<Px> img(W * H);
        for (size_t k = 0; k < W * H / 16; k++) {
            Px b[16];
            dxt5_read(pool.data() + o + k * 16, b);
            for (size_t i = 0; i < 16; i++) img[(k / (W / 4) * 4 + i / 4) * W + k % (W / 4) * 4 + i % 4] = b[i];
        }
        src.push_back(std::move(img));
    }
    std::vector<Px> px = src.empty() ? std::vector<Px>(W * H) : src[0];
    for (;;) {
        if (p >= e) return false;
        const uint8_t op = *p++;
        if (!op) break;
        uint64_t v[8] = {};
        const int count = op == 1 || op == 4 ? 4 : op == 2 ? 8 : op == 3 ? 5 : 0;
        if (!count) return false;
        for (int i = 0; i < count; i++) if (!get_varint(p, e, v[i]) || v[i] > 2048) return false;
        const uint64_t *r = op == 1 || op == 4 ? v : v + 1;   // (o retângulo; na cópia, o de origem)
        if (r[0] + r[2] > w || r[1] + r[3] > h) return false;
        const size_t x0 = size_t(r[0]), y0 = size_t(r[1]), rw = size_t(r[2]), rh = size_t(r[3]);
        if (op == 1) {
            if (e - p < 4) return false;
            const Px c = { p[0], p[1], p[2], p[3] };
            p += 4;
            for (size_t y = 0; y < rh; y++) std::fill_n(px.begin() + ptrdiff_t((y0 + y) * W + x0), rw, c);
        } else if (op == 2) {
            if (v[0] >= n || v[5] + v[3] > w || v[6] + v[4] > h) return false;
            for (size_t y = 0; y < rh; y++) for (size_t x = 0; x < rw; x++) {
                const Px &s = src[size_t(v[0])][(y0 + y) * W + x0 + x];
                Px &d = px[(size_t(v[6]) + y) * W + size_t(v[5]) + x];
                if (!v[7] || s.a > d.a) d = s;
            }
        } else if (op == 3) {
            if (v[0] >= w) return false;
            for (size_t y = y0; y < y0 + rh; y++) { const Px c = px[y * W + size_t(v[0])]; std::fill_n(px.begin() + ptrdiff_t(y * W + x0), rw, c); }
        } else {
            const size_t area = rw * rh;
            if (area * 4 > size_t(e - p)) return false;
            for (size_t i = 0; i < area; i++) {
                const int sa = p[3 * area + i];
                if (!sa) continue;
                Px &d = px[(y0 + i / rw) * W + x0 + i % rw];
                const int back = d.a * (255 - sa), all = sa * 255 + back;
                auto over = [&](int s, int b) { return uint8_t((s * sa * 255 + b * back + all / 2) / all); };
                d = { over(p[i], d.r), over(p[area + i], d.g), over(p[2 * area + i], d.b), uint8_t((all + 127) / 255) };
            }
            p += area * 4;
        }
    }
    dxt.resize(W * H);
    for (size_t k = 0; k < W * H / 16; k++) {
        Px b[16];
        bool keep = !src.empty();   // o bloco que não mudou fica com os bytes da ISO
        for (size_t i = 0; i < 16; i++) {
            const size_t q = (k / (W / 4) * 4 + i / 4) * W + k % (W / 4) * 4 + i % 4;
            b[i] = px[q];
            keep = keep && same(px[q], src[0][q]);
        }
        if (keep) memcpy(&dxt[k * 16], pool.data() + at[0] + k * 16, 16);
        else dxt5_write(b, &dxt[k * 16]);
    }
    return true;
}

bool add_images(Bytes &pool, const Bytes &images)
{
    Bytes all, one;
    for (const uint8_t *p = images.data(), *e = p + images.size(); p < e; ) {
        if (!render(pool, p, e, one)) return false;
        all.insert(all.end(), one.begin(), one.end());
    }
    pool.insert(pool.end(), all.begin(), all.end());
    return true;
}

// 0 copiar <posição> <tamanho>; 1 inserir <tamanho> <bytes>; 2 bloco <tamanho das operações> <operações do conteúdo>
bool run_ops(const Bytes &pool, const uint8_t *p, const uint8_t *e, Bytes &out, uint64_t limit, bool nested)
{
    while (p < e) {
        const uint8_t op = *p++;
        uint64_t a = 0, n = 0;
        if (op == 0) {
            if (!get_varint(p, e, a) || !get_varint(p, e, n) || a > pool.size() || n > pool.size() - a || n > limit - out.size()) return false;
            out.insert(out.end(), pool.begin() + ptrdiff_t(a), pool.begin() + ptrdiff_t(a + n));
        } else if (op == 1) {
            if (!get_varint(p, e, n) || n > uint64_t(e - p) || n > limit - out.size()) return false;
            out.insert(out.end(), p, p + n);
            p += n;
        } else if (op == 2 && !nested) {
            Bytes plain;
            if (!get_varint(p, e, n) || n > uint64_t(e - p) || !run_ops(pool, p, p + n, plain, 60000, true)) return false;
            p += n;
            const Bytes packed = bpe_pack(plain);
            if (packed.size() > limit - out.size()) return false;
            out.insert(out.end(), packed.begin(), packed.end());
        } else return false;
    }
    return true;
}

static const char kMagic[8] = { 'W', 'W', 'E', 'P', 'T', 'B', 'R', '2' };

bool load(const Bytes &wpt, std::vector<File> &files)
{
    files.clear();
    if (wpt.size() < 12 || memcmp(wpt.data(), kMagic, 8)) return false;
    mz_ulong size = le32(wpt.data() + 8);
    if (!size || size > (128u << 20)) return false;
    Bytes raw(size);
    if (mz_uncompress(raw.data(), &size, wpt.data() + 12, mz_ulong(wpt.size() - 12)) != MZ_OK || size != raw.size()) return false;
    const uint8_t *p = raw.data(), *e = p + raw.size();
    uint64_t n = 0, len = 0;
    if (!get_varint(p, e, n) || n > 1000) return false;
    for (; n; n--) {
        File f;
        if (!get_varint(p, e, len) || !len || len > 200 || len > uint64_t(e - p)) return false;
        f.path.assign(reinterpret_cast<const char *>(p), size_t(len));
        p += len;
        // (só arquivos dentro de pac/: o patch nunca escreve fora da pasta do mod)
        if (f.path.rfind("pac/", 0) != 0 || f.path.find("..") != std::string::npos ||
            f.path.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-./") != std::string::npos) return false;
        if (!get_varint(p, e, f.srcSize) || !get_varint(p, e, f.dstSize) || f.dstSize > (256u << 20) || e - p < 64) return false;
        memcpy(f.srcSha, p, 32); memcpy(f.dstSha, p + 32, 32);
        p += 64;
        for (Bytes *part : { &f.images, &f.ops }) {
            if (!get_varint(p, e, len) || len > uint64_t(e - p)) return false;
            part->assign(p, p + len);
            p += len;
        }
        files.push_back(std::move(f));
    }
    return p == e && !files.empty();
}

Bytes save(const std::vector<File> &files)
{
    Bytes raw;
    put_varint(raw, files.size());
    for (const File &f : files) {
        put_varint(raw, f.path.size());
        raw.insert(raw.end(), f.path.begin(), f.path.end());
        put_varint(raw, f.srcSize);
        put_varint(raw, f.dstSize);
        raw.insert(raw.end(), f.srcSha, f.srcSha + 32);
        raw.insert(raw.end(), f.dstSha, f.dstSha + 32);
        for (const Bytes *part : { &f.images, &f.ops }) {
            put_varint(raw, part->size());
            raw.insert(raw.end(), part->begin(), part->end());
        }
    }
    mz_ulong n = mz_compressBound(mz_ulong(raw.size()));
    Bytes out(12 + n);
    memcpy(out.data(), kMagic, 8);
    for (int i = 0; i < 4; i++) out[8 + i] = uint8_t(raw.size() >> (8 * i));
    if (mz_compress2(out.data() + 12, &n, raw.data(), mz_ulong(raw.size()), 9) != MZ_OK) return {};
    out.resize(12 + n);
    return out;
}

bool apply(const std::vector<File> &files, const Reader &read, const Writer &write, std::atomic<int> *percent, std::string &err)
{
    uint64_t all = 0, done = 0;
    for (const File &f : files) all += f.dstSize;
    for (const File &f : files) {
        Bytes src, out;
        uint8_t sha[32];
        if (!read(f.path, src)) { err = "Não foi possível ler os arquivos do jogo na ISO."; return false; }
        if (src.size() != f.srcSize || !sha256(src, sha) || memcmp(sha, f.srcSha, 32)) {
            err = "Esta cópia do jogo é de outra edição: a tradução foi feita para a edição EUA/Europa.";
            return false;
        }
        Bytes pool = make_pool(src);
        out.reserve(size_t(f.dstSize));
        if (!add_images(pool, f.images) || !run_ops(pool, f.ops.data(), f.ops.data() + f.ops.size(), out, f.dstSize, false) || out.size() != f.dstSize ||
            !sha256(out, sha) || memcmp(sha, f.dstSha, 32)) { err = "O arquivo traduzido não conferiu. Nada foi trocado."; return false; }
        if (!write(f.path, out)) { err = "Não foi possível gravar a tradução. Há espaço no disco?"; return false; }
        done += f.dstSize;
        if (percent) *percent = int(done * 100 / std::max<uint64_t>(1, all));
    }
    return true;
}

}  // namespace ptbr
