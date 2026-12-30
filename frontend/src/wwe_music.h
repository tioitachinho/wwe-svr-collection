// WWE SmackDown vs. Raw Collection - a musica dos jogos WWE para o sistema de musica do COGBox (ver wwe_music.cpp).
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace gamesound { struct Wave; }

namespace wwe_music {

struct YafEntry { uint32_t id = 0, size = 0, off = 0; };

bool read_range(const std::string &copy, const std::string &rel, uint64_t off, size_t len, std::vector<uint8_t> &out,
                uint64_t *fileSize);
// As faixas de um arquivo .yaf da copia (ISO ou pasta extraida).
bool yaf_table(const std::string &copy, const std::string &rel, std::vector<YafEntry> &out, std::string &why);
// Uma faixa decodificada para PCM 16 bits estereo a 44,1 kHz (o formato do music.cpp).
bool decode(const std::string &copy, const std::string &rel, const YafEntry &e, std::vector<int16_t> &pcm, std::string &why,
            bool (*cancel)(void *), void *ctx);
// 2007: uma onda de um banco XACT (.xwb) da copia, pelo numero dela no banco, decodificada como a de cima.
bool xwb_decode(const std::string &copy, const std::string &rel, uint32_t index, std::vector<int16_t> &pcm, std::string &why,
                bool (*cancel)(void *), void *ctx);
// --wwemusic: o relatorio de todas as faixas (e os WAV, se pedido).
int scan(const std::string &copy, const std::string &rel, const std::string &report, const std::string &dumpDir);

// 2011: uma das 19 musicas do menu (sound\Music.pck da instalacao), decodificada pelo vgmstream do port num WAV.
int menu_songs_2011();
bool song_2011(const std::string &port, int index, const std::string &wavOut, std::string &why);

}  // namespace wwe_music
