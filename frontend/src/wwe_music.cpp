// WWE SmackDown vs. Raw Collection - a musica dos proprios jogos para a biblioteca (o sistema de musica do COGBox,
// music.cpp, com uma fonte WWE). Justificativa tecnica (AGENTS.md): o COGBox le ondas XMA de pacotes UE3 dos Gears; os
// WWE 2008-2010 guardam a musica em arquivos "SFAY" (.yaf) da Yuke's, cada faixa um RIFF WAVE em XMA1 (0x0165, 48 kHz).
// Aqui fica so a leitura do .yaf e a montagem do registro que o decodificador do COGBox (gamesound::xma_decode, FFmpeg)
// ja aceita (o layout do UE3: tamanho do formato, da tabela de busca e dos dados em big-endian, depois os tres).
// Nada e copiado nem gravado: as faixas sao lidas da copia do jogador (ISO pelo x360fs, ou pasta extraida).
//
// Formato SFAY (lido das ISOs dos tres anos, 01/12/2026): "SFAY", ..., nome do arquivo, numero de faixas (u32 LE em
// 0x18), tamanho do cabecalho (0x1C), tamanho de cada entrada (0x24, 12); as entradas comecam em 0x28: id, tamanho e
// posicao no arquivo (u32 LE cada); na pratica, a partir de 0x2C, cada entrada e tamanho, posicao e id.
#include "wwe_music.h"
#include "gamesound.h"
#include "util.h"
#include "x360fs.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>

namespace wwe_music {
namespace {

uint32_t le32(const uint8_t *p) { return uint32_t(p[3]) << 24 | uint32_t(p[2]) << 16 | uint32_t(p[1]) << 8 | p[0]; }
uint16_t le16(const uint8_t *p) { return uint16_t(p[1] << 8 | p[0]); }
void put_be32(std::vector<uint8_t> &v, uint32_t x)
{
    v.push_back(uint8_t(x >> 24)); v.push_back(uint8_t(x >> 16)); v.push_back(uint8_t(x >> 8)); v.push_back(uint8_t(x));
}

}  // namespace

// Um trecho de um arquivo da copia: pasta extraida (arquivo comum) ou imagem de disco (x360fs, sem extrair).
bool read_range(const std::string &copy, const std::string &rel, uint64_t off, size_t len, std::vector<uint8_t> &out,
                uint64_t *fileSize)
{
    namespace fs = std::filesystem;
    out.clear();
    std::error_code ec;
    const fs::path base = fs::u8path(copy);
    if (fs::is_directory(base, ec)) {
        std::string r = rel;
        for (char &c : r) if (c == '/') c = '\\';
        const fs::path p = fs::u8path(join(copy, r));
        const uint64_t sz = fs::file_size(p, ec);
        if (ec) return false;
        if (fileSize) *fileSize = sz;
        if (off > sz) return false;
        len = size_t(std::min<uint64_t>(len, sz - off));
        std::ifstream f(p, std::ios::binary);
        f.seekg(std::streamoff(off));
        out.resize(len);
        f.read(reinterpret_cast<char *>(out.data()), std::streamsize(len));
        return size_t(f.gcount()) == len;
    }
    return x360fs::image_read_file(base, rel, off, len, out, fileSize);
}

bool yaf_table(const std::string &copy, const std::string &rel, std::vector<YafEntry> &out, std::string &why)
{
    out.clear();
    std::vector<uint8_t> h;
    uint64_t size = 0;
    if (!read_range(copy, rel, 0, 0x28, h, &size) || h.size() < 0x28) { why = "arquivo de musica nao encontrado"; return false; }
    if (std::memcmp(h.data(), "SFAY", 4) != 0) { why = "nao e um arquivo SFAY"; return false; }
    const uint32_t count = le32(&h[0x18]), entry = le32(&h[0x24]);
    if (count == 0 || count > 4096 || entry < 12 || entry > 64) { why = "tabela SFAY invalida"; return false; }
    // (cada entrada, a partir de 0x2C: tamanho, posicao e id da faixa - conferido pelos grupos de variantes de um mesmo
    // tema, que so ficam com a mesma duracao lidos assim)
    if (!read_range(copy, rel, 0x2C, size_t(count) * entry, h, nullptr) || h.size() != size_t(count) * entry) {
        why = "tabela SFAY incompleta";
        return false;
    }
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t *e = &h[size_t(i) * entry];
        YafEntry y{ le32(e + 8), le32(e), le32(e + 4) };
        if (y.size >= 64 && uint64_t(y.off) + y.size <= size) out.push_back(y);
    }
    return !out.empty();
}

bool yaf_wave(const std::string &copy, const std::string &rel, const YafEntry &e, std::vector<uint8_t> &record,
              gamesound::Wave &w, std::string &why)
{
    record.clear();
    std::vector<uint8_t> b;
    if (e.size > (96u << 20) || !read_range(copy, rel, e.off, e.size, b, nullptr) || b.size() != e.size) { why = "faixa ilegivel"; return false; }
    if (std::memcmp(b.data(), "RIFF", 4) != 0 || std::memcmp(&b[8], "WAVE", 4) != 0) { why = "faixa sem RIFF WAVE"; return false; }
    const uint8_t *fmt = nullptr, *data = nullptr;
    uint32_t fmtSize = 0, dataSize = 0;
    for (size_t p = 12; p + 8 <= b.size();) {
        const uint32_t cs = le32(&b[p + 4]);
        if (p + 8 + cs > b.size()) break;
        if (!std::memcmp(&b[p], "fmt ", 4)) { fmt = &b[p + 8]; fmtSize = cs; }
        else if (!std::memcmp(&b[p], "data", 4)) { data = &b[p + 8]; dataSize = cs; }
        p += 8 + cs + (cs & 1);
    }
    if (!fmt || !data || fmtSize < 18) { why = "faixa sem formato"; return false; }
    // 2010 em diante: XMA2WAVEFORMATEX (0x166, WAVEFORMATEX de 18 bytes + 34 de extensao, little-endian). O caminho de
    // 0x34 bytes do xma_decode le o SamplesEncoded da extensao em big-endian (o layout do UE3): ele vai trocado aqui.
    if (le16(fmt) == 0x166 && fmtSize >= 0x34) {
        const uint32_t dsz = dataSize - dataSize % 2048;
        put_be32(record, 0x34);
        put_be32(record, 0);
        put_be32(record, dsz);
        const size_t at = record.size();
        record.insert(record.end(), fmt, fmt + 0x34);
        const uint32_t samples = le32(fmt + 18 + 6);
        record[at + 18 + 6] = uint8_t(samples >> 24); record[at + 18 + 7] = uint8_t(samples >> 16);
        record[at + 18 + 8] = uint8_t(samples >> 8); record[at + 18 + 9] = uint8_t(samples);
        record.insert(record.end(), data, data + dsz);
        w = gamesound::Wave{};
        w.size = record.size();
        w.xma = 2;
        w.channels = le16(fmt + 2);
        w.rate = int(le32(fmt + 4));
        w.samples = samples;
        return w.channels >= 1 && w.rate > 0;
    }
    // XMAWAVEFORMAT (XMA1, little-endian): tag 0x165, ..., NumStreams em +8, e 20 bytes por stream depois de 12
    if (fmtSize < 32 || le16(fmt) != 0x165) { why = "formato de audio " + std::to_string(le16(fmt)) + " nao suportado"; return false; }
    const uint16_t streams = le16(fmt + 8);
    if (streams < 1 || streams > 8 || fmtSize < 12u + 20u * streams) { why = "formato XMA1 invalido"; return false; }
    int channels = 0;
    for (int s = 0; s < streams; s++) channels += fmt[12 + 20 * s + 17];
    const uint32_t rate = le32(fmt + 12 + 4);
    put_be32(record, 12u + 20u * streams);
    put_be32(record, 0);
    put_be32(record, dataSize - dataSize % 2048);
    record.insert(record.end(), fmt, fmt + 12 + 20 * streams);
    record.insert(record.end(), data, data + (dataSize - dataSize % 2048));
    w = gamesound::Wave{};
    w.at = 0;
    w.size = record.size();
    w.xma = 1;
    w.le = true;
    w.channels = channels > 0 ? channels : 2;
    w.rate = int(rate ? rate : 48000);
    w.samples = 0;
    return true;
}

bool decode(const std::string &copy, const std::string &rel, const YafEntry &e, std::vector<int16_t> &pcm, std::string &why,
            bool (*cancel)(void *), void *ctx)
{
    std::vector<uint8_t> rec;
    gamesound::Wave w;
    if (!yaf_wave(copy, rel, e, rec, w, why)) return false;
    return gamesound::xma_decode(rec, w, pcm, why, cancel, ctx);
}

// --wwemusic <copia> <arquivo .yaf> <relatorio> [pasta para os WAV]: cada faixa decodificada, com a duracao (para
// cruzar com a trilha da epoca e escolher as faixas principais).
int scan(const std::string &copy, const std::string &rel, const std::string &report, const std::string &dumpDir)
{
    std::string log, why;
    std::vector<YafEntry> t;
    if (!gamesound::xma_available(&why)) { write_file(report, "sem decodificador XMA: " + why + "\r\n"); return 3; }
    if (!yaf_table(copy, rel, t, why)) { write_file(report, why + "\r\n"); return 2; }
    char b[256];
    for (size_t i = 0; i < t.size(); i++) {
        std::vector<int16_t> pcm;
        std::string err;
        const bool ok = decode(copy, rel, t[i], pcm, err, nullptr, nullptr);
        double sum = 0;
        for (size_t k = 0; ok && k < pcm.size(); k += 64) sum += double(pcm[k]) * pcm[k];
        const double rms = ok && pcm.size() ? std::sqrt(sum / double((pcm.size() + 63) / 64)) : 0;
        snprintf(b, sizeof b, "%zu\tid=%u\tbytes=%u\tsegundos=%.1f\trms=%.0f\t%s\r\n", i, t[i].id, t[i].size,
                 ok ? pcm.size() / 2.0 / 44100.0 : 0.0, rms, ok ? "ok" : err.c_str());
        log += b;
        if (ok && !dumpDir.empty()) {
            std::string wav = "RIFF0000WAVEfmt ";
            auto u32 = [&](uint32_t x) { for (int k = 0; k < 4; k++) wav += char(x >> (8 * k)); };
            auto u16 = [&](uint16_t x) { wav += char(x); wav += char(x >> 8); };
            u32(16); u16(1); u16(2); u32(44100); u32(44100 * 4); u16(4); u16(16);
            wav += "data";
            u32(uint32_t(pcm.size() * 2));
            wav.append(reinterpret_cast<const char *>(pcm.data()), pcm.size() * 2);
            const uint32_t riff = uint32_t(wav.size() - 8);
            for (int k = 0; k < 4; k++) wav[4 + k] = char(riff >> (8 * k));
            snprintf(b, sizeof b, "%03zu-id%u.wav", i, t[i].id);
            write_file(join(dumpDir, b), wav);
        }
    }
    write_file(report, log);
    return 0;
}

}  // namespace wwe_music
