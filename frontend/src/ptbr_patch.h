// 0.1.3: a tradução para o português do SvR 2009, montada no PC do jogador a partir da ISO dele.
//
// traducao\ptbr-2009.wpt não traz arquivos do jogo: para cada arquivo .pac traz o SHA-256 do original e do resultado e uma
// lista de operações (copiar um trecho do original, inserir bytes novos, recomprimir um bloco). Os bytes novos são os
// textos em português, os desenhos refeitos e as tabelas de posição. Sem a ISO do jogador nada pode ser montado.
// Implementação própria: os .pac têm blocos "BPE " recomprimidos, que um patch binário comum (xdelta) levaria quase
// inteiros, com texto original dentro. Aqui o patch é feito sobre o conteúdo descomprimido.
// Letreiros: o patch leva só o texto desenhado por este projeto, numa camada transparente, e instruções (apagar, copiar um
// pedaço, pôr a camada). O fundo vem da imagem da ISO: decodifica-se o DXT5, monta-se e codifica-se de novo aqui.
#pragma once
#include <atomic>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace ptbr {

using Bytes = std::vector<uint8_t>;
using Reader = std::function<bool(const std::string &path, Bytes &out)>;                 // um arquivo original
using Writer = std::function<bool(const std::string &path, const Bytes &data)>;          // um arquivo pronto

struct File { std::string path; uint64_t srcSize = 0, dstSize = 0; uint8_t srcSha[32] = {}, dstSha[32] = {}; Bytes images, ops; };

bool load(const Bytes &wpt, std::vector<File> &files);
Bytes save(const std::vector<File> &files);
// Monta todos os arquivos; confere o original antes e o resultado depois. err em português.
bool apply(const std::vector<File> &files, const Reader &read, const Writer &write, std::atomic<int> *percent, std::string &err);

// (usados também pela ferramenta que faz o patch: frontend/tools/ptbr_patch_build.cpp)
struct Block { size_t begin, end; Bytes plain; };
bool bpe_blocks(const uint8_t *d, size_t n, std::vector<Block> &out, size_t &total);     // d aponta para "BPE "
Bytes bpe_pack(const Bytes &plain);
Bytes make_pool(const Bytes &src);                                                       // o original e tudo que ele traz comprimido
bool render(const Bytes &pool, const uint8_t *&p, const uint8_t *e, Bytes &dxt);         // um letreiro, em blocos DXT5
bool add_images(Bytes &pool, const Bytes &images);                                       // todos os do arquivo, ao fim do pool
bool run_ops(const Bytes &pool, const uint8_t *p, const uint8_t *e, Bytes &out, uint64_t limit, bool nested);
void put_varint(Bytes &b, uint64_t v);
bool sha256(const Bytes &b, uint8_t out[32]);

}  // namespace ptbr
