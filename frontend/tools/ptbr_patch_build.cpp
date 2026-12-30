// Ferramenta local (não vai no pacote): faz traducao/ptbr-2009.wpt comparando os .pac originais com os traduzidos.
// Uso: ptbr_patch_build <pasta original> <pasta traduzida> <saida.wpt> <literais.bin> <pasta dos letreiros>   (as pastas têm pac/...)
//      ptbr_patch_build render <letreiro.txt> <saida.dxt>
// literais.bin: todos os bytes que o patch leva, para a auditoria (menos as camadas, que estão na pasta dos letreiros).
// Letreiros: lista.txt tem "pac/arquivo.pac|letreiro.txt" por linha. Cada letreiro.txt: "W H", "S arquivo.dxt" (imagem da ISO, só
// para achar a posição; não vai no patch), "C x y l a r g b a", "P j sx sy l a dx dy m", "H sx x y l a", "L camada.rgba" (do
// tamanho da imagem, desenhada sobre fundo vazio).
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <algorithm>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include "../src/ptbr_patch.h"
namespace fs = std::filesystem;
using ptbr::Bytes;
static Bytes slurp(const fs::path &p) { std::ifstream f(p, std::ios::binary); return Bytes(std::istreambuf_iterator<char>(f), {}); }
static constexpr size_t kBits = 25, kKey = 8;
static uint32_t hash8(const uint8_t *p) { uint64_t v; memcpy(&v, p, 8); return uint32_t((v * 0x9E3779B97F4A7C15ull) >> (64 - kBits)); }
struct Index {
    const Bytes &pool; std::vector<uint32_t> head; std::unordered_map<uint64_t, uint32_t> images;   // images: exato, os letreiros montados
    void add_tail(size_t from) { for (size_t i = pool.size() < kKey ? 0 : pool.size() - kKey + 1; i-- > from; ) { uint64_t v; memcpy(&v, &pool[i], 8); images[v] = uint32_t(i); } }
    explicit Index(const Bytes &p) : pool(p), head(size_t(1) << kBits, ~0u) { for (size_t i = p.size() < kKey ? 0 : p.size() - kKey + 1; i-- > 0; ) head[hash8(&p[i])] = uint32_t(i); }
};
static void delta(const Index &ix, const uint8_t *d, size_t n, Bytes &ops, Bytes &lit)
{
    size_t start = 0, next = 0;
    auto flush = [&](size_t to) { if (to > start) { ops.push_back(1); ptbr::put_varint(ops, to - start); ops.insert(ops.end(), d + start, d + to); lit.insert(lit.end(), d + start, d + to); lit.push_back(0xFF); lit.push_back(0xFE); lit.push_back(0xFF); } };
    auto run = [&](size_t at, size_t i) { size_t k = 0; while (at + k < ix.pool.size() && i + k < n && ix.pool[at + k] == d[i + k]) k++; return k; };
    for (size_t i = 0; i < n; ) {
        size_t at = 0, len = 0;
        if (next) { const size_t cand = next + (i - start); const size_t k = run(cand, i); if (k >= kKey) { at = cand; len = k; } }   // retoma o mesmo alinhamento
        if (i + kKey <= n) { const uint32_t h = ix.head[hash8(d + i)]; if (h != ~0u) { const size_t k = run(h, i); if (k >= kKey && k > len + 8) { at = h; len = k; } } }
        if (i + kKey <= n) { uint64_t v; memcpy(&v, d + i, 8); if (auto it = ix.images.find(v); it != ix.images.end()) { const size_t k = run(it->second, i); if (k > len + 8 || (len < kKey && k >= kKey)) { at = it->second; len = k; } } }
        if (len < kKey) { i++; continue; }
        while (i > start && at > 0 && ix.pool[at - 1] == d[i - 1]) { i--; at--; len++; }
        flush(i);
        ops.push_back(0); ptbr::put_varint(ops, at); ptbr::put_varint(ops, len);
        i += len; start = i; next = at + len;
    }
    flush(n);
}
static bool program(const fs::path &txt, const Bytes &pool, bool fake, Bytes &out, Bytes *fakePool)
{
    std::ifstream f(txt); std::string line; std::vector<uint64_t> at; Bytes ops; uint64_t w = 0, h = 0;
    std::getline(f, line); std::istringstream(line) >> w >> h;
    while (std::getline(f, line)) {
        std::istringstream s(line); std::string k, name; uint64_t v; if (!(s >> k)) continue;
        if (k == "S") {
            s >> name; const Bytes img = slurp(txt.parent_path() / name); if (img.size() != w * h) { printf("tamanho: %s\n", name.c_str()); return false; }
            if (fake) { at.push_back(fakePool->size()); fakePool->insert(fakePool->end(), img.begin(), img.end()); continue; }
            auto it = std::search(pool.begin(), pool.end(), std::boyer_moore_horspool_searcher(img.begin(), img.end()));
            if (it == pool.end()) { printf("nao achei %s\n", name.c_str()); return false; }
            at.push_back(uint64_t(it - pool.begin()));
        } else if (k == "C") { ops.push_back(1); for (int i = 0; i < 8; i++) { s >> v; if (i < 4) ptbr::put_varint(ops, v); else ops.push_back(uint8_t(v)); } }
        else if (k == "P") { ops.push_back(2); for (int i = 0; i < 8; i++) { s >> v; ptbr::put_varint(ops, v); } }
        else if (k == "H") { ops.push_back(3); for (int i = 0; i < 5; i++) { s >> v; ptbr::put_varint(ops, v); } }
        else if (k == "L") {
            s >> name; const Bytes a = slurp(txt.parent_path() / name); if (a.size() != w * h * 4) return false;
            uint64_t x0 = w, y0 = h, x1 = 0, y1 = 0;
            for (uint64_t y = 0; y < h; y++) for (uint64_t x = 0; x < w; x++) if (a[(y * w + x) * 4 + 3]) { x0 = std::min(x0, x); x1 = std::max(x1, x + 1); y0 = std::min(y0, y); y1 = std::max(y1, y + 1); }
            ops.push_back(4); for (uint64_t q : { x0, y0, x1 - x0, y1 - y0 }) ptbr::put_varint(ops, q);
            for (int c = 0; c < 4; c++) for (uint64_t y = y0; y < y1; y++) for (uint64_t x = x0; x < x1; x++) { const uint8_t *q = &a[(y * w + x) * 4]; ops.push_back(q[3] ? q[c] : 0); }
        } else return false;
    }
    ptbr::put_varint(out, w); ptbr::put_varint(out, h); ptbr::put_varint(out, at.size()); for (uint64_t o : at) ptbr::put_varint(out, o);
    out.insert(out.end(), ops.begin(), ops.end()); out.push_back(0); return true;
}
int main(int argc, char **argv)
{
    if (argc >= 4 && !strcmp(argv[1], "render")) {
        for (int i = 2; i + 1 < argc; i += 2) {
            Bytes pool, prog, dxt; if (!program(argv[i], pool, true, prog, &pool)) { printf("ERRO %s\n", argv[i]); return 1; }
            const uint8_t *p = prog.data(); if (!ptbr::render(pool, p, prog.data() + prog.size(), dxt)) { printf("ERRO %s\n", argv[i]); return 1; }
            std::ofstream(argv[i + 1], std::ios::binary).write((const char *)dxt.data(), dxt.size());
        }
        return 0;
    }
    if (argc < 6) return 2;
    std::vector<ptbr::File> files; Bytes lit;
    std::vector<fs::path> list;
    for (auto &e : fs::recursive_directory_iterator(argv[2])) if (e.is_regular_file()) list.push_back(fs::relative(e.path(), argv[2]));
    std::sort(list.begin(), list.end());
    for (const fs::path &rel : list) {
        const Bytes src = slurp(fs::path(argv[1]) / rel), dst = slurp(fs::path(argv[2]) / rel);
        ptbr::File f; f.path = rel.generic_string(); f.srcSize = src.size(); f.dstSize = dst.size();
        ptbr::sha256(src, f.srcSha); ptbr::sha256(dst, f.dstSha);
        Bytes pool = ptbr::make_pool(src);
        { std::ifstream l(fs::path(argv[5]) / "lista.txt"); std::string s; while (std::getline(l, s)) { const size_t q = s.find('|'); if (q != s.npos && s.substr(0, q) == f.path && !program(fs::path(argv[5]) / s.substr(q + 1), pool, false, f.images, nullptr)) { printf("ERRO %s\n", s.c_str()); return 1; } } }
        const size_t tail = pool.size(); if (!ptbr::add_images(pool, f.images)) { printf("ERRO montar\n"); return 1; }
        Index ix(pool); ix.add_tail(tail);
        std::set<Bytes> known; std::vector<ptbr::Block> bl; size_t total = 0;
        for (size_t i = 0; i + 16 < src.size(); i++) if (src[i] == 'B' && ptbr::bpe_blocks(&src[i], src.size() - i, bl, total)) { for (auto &b : bl) known.insert(Bytes(&src[i] + b.begin, &src[i] + b.end)); i += total - 1; }
        size_t from = 0, packed = 0, odd = 0, before = lit.size();
        for (size_t i = 0; i + 16 < dst.size(); i++) {
            if (dst[i] != 'B' || !ptbr::bpe_blocks(&dst[i], dst.size() - i, bl, total)) continue;
            for (auto &b : bl) {
                const Bytes raw(&dst[i] + b.begin, &dst[i] + b.end);
                if (known.count(raw)) continue;
                if (ptbr::bpe_pack(b.plain) != raw) { odd++; continue; }
                delta(ix, &dst[from], i + b.begin - from, f.ops, lit);
                Bytes sub; delta(ix, b.plain.data(), b.plain.size(), sub, lit);
                f.ops.push_back(2); ptbr::put_varint(f.ops, sub.size()); f.ops.insert(f.ops.end(), sub.begin(), sub.end());
                from = i + b.end; packed++;
            }
            i += total - 1;
        }
        delta(ix, dst.data() + from, dst.size() - from, f.ops, lit);
        printf("%-22s %10zu -> %10zu  pool %10zu  blocos %5zu  sem par %zu  ops %8zu  novos %8zu\n", f.path.c_str(), src.size(), dst.size(), pool.size(), packed, odd, f.ops.size(), lit.size() - before); fflush(stdout);
        files.push_back(std::move(f));
    }
    const Bytes w = ptbr::save(files); std::ofstream(argv[3], std::ios::binary).write((const char *)w.data(), w.size()); std::ofstream(argv[4], std::ios::binary).write((const char *)lit.data(), lit.size());
    std::vector<ptbr::File> back; std::string err; const fs::path a = argv[1], b = argv[2];
    const bool ok = ptbr::load(w, back) && ptbr::apply(back, [&](const std::string &p, Bytes &o) { o = slurp(a / p); return !o.empty(); }, [&](const std::string &p, const Bytes &o) { return slurp(b / p) == o; }, nullptr, err);
    printf("patch %zu bytes; conferencia: %s %s\n", w.size(), ok ? "igual" : "FALHOU", err.c_str());
    return ok ? 0 : 1;
}
