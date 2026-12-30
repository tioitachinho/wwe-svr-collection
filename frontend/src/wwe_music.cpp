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
#include <windows.h>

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

// 2007: um banco de ondas XACT do Xbox 360 (big-endian, versao 39; lido da ISO em 30/12/2026): "DNBW", versao e cinco
// trechos (posicao, tamanho): dados do banco (numero de ondas em +4, tamanho de cada entrada em +0x48), entradas, tabelas de
// busca, nomes e ondas. Cada entrada: duracao, formato (2 bits do tipo, 3 de canais, 18 da taxa), posicao e tamanho dos
// pacotes XMA1, sem cabecalho RIFF: o XMAWAVEFORMAT que o decodificador espera e montado aqui.
bool xwb_decode(const std::string &copy, const std::string &rel, uint32_t index, std::vector<int16_t> &pcm, std::string &why,
                bool (*cancel)(void *), void *ctx)
{
    const auto be = [](const uint8_t *p) { return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3]; };
    std::vector<uint8_t> h, b;
    uint64_t size = 0;
    if (!read_range(copy, rel, 0, 48, h, &size) || h.size() < 48) { why = "arquivo de musica nao encontrado"; return false; }
    if (std::memcmp(h.data(), "DNBW", 4) != 0 || be(&h[4]) != 39) { why = "nao e um banco XACT conhecido"; return false; }
    const uint32_t bank = be(&h[8]), table = be(&h[16]), waves = be(&h[40]);
    if (!read_range(copy, rel, bank, 96, b, nullptr) || b.size() < 96) { why = "banco incompleto"; return false; }
    const uint32_t count = be(&b[4]), entry = be(&b[72]);
    if (index >= count || entry < 24 || entry > 64) { why = "onda fora do banco"; return false; }
    if (!read_range(copy, rel, uint64_t(table) + uint64_t(index) * entry, 24, b, nullptr) || b.size() < 24) { why = "tabela incompleta"; return false; }
    const uint32_t fmt = be(&b[4]), off = be(&b[8]), bytes = be(&b[12]);
    const uint32_t channels = fmt >> 2 & 7, rate = fmt >> 5 & 0x3FFFF;
    if ((fmt & 3) != 1 || channels < 1 || channels > 2 || rate < 8000 || bytes < 2048 || bytes % 2048 || bytes > (96u << 20) ||
        uint64_t(waves) + off + bytes > size) { why = "onda em formato nao suportado"; return false; }
    if (!read_range(copy, rel, uint64_t(waves) + off, bytes, b, nullptr) || b.size() != bytes) { why = "faixa ilegivel"; return false; }
    uint8_t f[32] = { 0x65, 0x01, 16, 0 };               // XMAWAVEFORMAT little-endian, uma stream
    f[8] = 1;
    for (int k = 0; k < 4; k++) f[12 + 4 + k] = uint8_t(rate >> (8 * k));
    f[12 + 17] = uint8_t(channels);
    f[12 + 18] = channels == 2 ? 3 : 1;
    std::vector<uint8_t> rec;
    rec.reserve(12 + sizeof f + bytes);
    put_be32(rec, sizeof f);
    put_be32(rec, 0);
    put_be32(rec, bytes);
    rec.insert(rec.end(), f, f + sizeof f);
    rec.insert(rec.end(), b.begin(), b.end());
    gamesound::Wave w;
    w.size = rec.size();
    w.xma = 1;
    w.le = true;
    w.channels = int(channels);
    w.rate = int(rate);
    return gamesound::xma_decode(rec, w, pcm, why, cancel, ctx);
}

// --wwemusic <copia> <arquivo .yaf> <relatorio> [pasta para os WAV]: cada faixa decodificada, com a duracao (para
// cruzar com a trilha da epoca e escolher as faixas principais).
int scan(const std::string &copy, const std::string &rel, const std::string &report, const std::string &dumpDir)
{
    std::string log, why;
    std::vector<YafEntry> t;
    if (!gamesound::xma_available(&why)) { write_file(report, "sem decodificador XMA: " + why + "\r\n"); return 3; }
    const bool xwb = rel.size() > 4 && rel.compare(rel.size() - 4, 4, ".xwb") == 0;   // 2007: as 12 da trilha
    if (xwb) for (uint32_t i = 228; i < 240; i++) t.push_back({ i, 0, 0 });
    else if (!yaf_table(copy, rel, t, why)) { write_file(report, why + "\r\n"); return 2; }
    char b[256];
    for (size_t i = 0; i < t.size(); i++) {
        std::vector<int16_t> pcm;
        std::string err;
        const bool ok = xwb ? xwb_decode(copy, rel, t[i].id, pcm, err, nullptr, nullptr) : decode(copy, rel, t[i], pcm, err, nullptr, nullptr);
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


// ---- 2011: Wwise (sound\Music.pck da instalacao) ----------------------------------------------------------------------
// As 19 musicas que o menu do jogo toca (o container 37CCA250 do Play_Menu_Music, na ordem do jukebox.cpp do port:
// 10 temas originais e 9 temas de menu). Cada objeto Sound do banco do System.pck aponta para uma midia (.wem) do
// Music.pck; estes sao os ids dessas midias (pesquisa de 01/12/2026, conferida pelas duracoes do jukebox.cpp).
static const uint32_t kMenu2011[19] = {
    0x2B6F12C9, 0x1C4AC305, 0x03ED7D8E, 0x3452100B, 0x3E3C82A9, 0x0F23140F, 0x094DC81E, 0x02D3317F, 0x0949AFCE,
    0x03EB7C0A, 0x0150F701, 0x1F122DD7, 0x17082D8A, 0x281C3A91, 0x02E44C2B, 0x119A116A, 0x03E2B690, 0x1C4DCFCB,
    0x3CC0D7CF,
};

int menu_songs_2011() { return 19; }

// O AKPK (big-endian): "AKPK", tamanho do cabecalho, versao, tamanhos do mapa de idiomas, da tabela de bancos e da tabela
// de streams; cada entrada de stream tem id, tamanho do bloco, tamanho (64 bits), bloco inicial e idioma (24 bytes).
static uint32_t be32(const uint8_t *p) { return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3]; }

bool song_2011(const std::string &port, int index, const std::string &wavOut, std::string &why)
{
    if (index < 0 || index >= 19) { why = "musica fora da lista"; return false; }
    const std::string pck = join(join(port, "sound"), "Music.pck");
    std::vector<uint8_t> h;
    if (!read_range(port, "sound/Music.pck", 0, 24, h, nullptr) || h.size() < 24 || std::memcmp(h.data(), "AKPK", 4) != 0) {
        why = "Music.pck nao encontrado";
        return false;
    }
    const uint32_t hdr = be32(&h[4]), lang = be32(&h[12]), banks = be32(&h[16]);
    if (hdr > (1u << 20) || !read_range(port, "sound/Music.pck", 0, hdr + 8, h, nullptr)) { why = "cabecalho AKPK invalido"; return false; }
    const size_t at = 24 + size_t(lang) + banks;
    if (at + 4 > h.size()) { why = "tabela de streams ausente"; return false; }
    const uint32_t n = be32(&h[at]);
    uint64_t off = 0, size = 0;
    for (uint32_t i = 0; i < n && at + 4 + 24 * size_t(i + 1) <= h.size(); i++) {
        const uint8_t *e = &h[at + 4 + 24 * size_t(i)];
        if (be32(e) != kMenu2011[index]) continue;
        size = (uint64_t(be32(e + 8)) << 32) | be32(e + 12);
        off = uint64_t(be32(e + 16)) * be32(e + 4);
        break;
    }
    std::vector<uint8_t> wem;
    if (!size || size > (64u << 20) || !read_range(port, "sound/Music.pck", off, size_t(size), wem, nullptr) ||
        wem.size() != size || std::memcmp(wem.data(), "RIFX", 4) != 0) {
        why = "musica nao encontrada no Music.pck";
        return false;
    }
    // o vgmstream que o port do 2011 traz (Mod Maker Tools\vgmstream, licenca ISC) decodifica o Wwise Vorbis / XMA2
    const std::string cli = join(join(join(port, "Mod Maker Tools"), "vgmstream"), "vgmstream-cli.exe");
    if (!file_exists(cli)) { why = "vgmstream do port ausente"; return false; }
    const std::string wemPath = wavOut + ".wem";
    if (!write_file(wemPath, std::string(reinterpret_cast<const char *>(wem.data()), wem.size()))) { why = "sem espaco temporario"; return false; }
    std::wstring cmd = L"\"" + widen(cli) + L"\" -i -o \"" + widen(wavOut) + L"\" \"" + widen(wemPath) + L"\"";
    STARTUPINFOW si{};
    si.cb = sizeof si;
    PROCESS_INFORMATION pi{};
    bool ok = false;
    if (CreateProcessW(widen(cli).c_str(), cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        WaitForSingleObject(pi.hProcess, 60000);
        DWORD code = 1;
        GetExitCodeProcess(pi.hProcess, &code);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        ok = code == 0 && file_exists(wavOut);
    }
    DeleteFileW(widen(wemPath).c_str());
    if (!ok) why = "o vgmstream nao decodificou a musica";
    return ok;
}

}  // namespace wwe_music
