// WWE SmackDown vs. Raw Collection - as opcoes reais de cada port para as paginas de configuracao do COGBox.
//
// Justificativa tecnica (AGENTS.md, "importar e adaptar"): o catalogo gears_settings do COGBox descreve cvars e linha de
// comando dos Gears e nao se aplica aos ports WWE. Aqui fica apenas o catalogo WWE: as mesmas linhas que o menu F1 de
// cada port (settings_menu.h, 2008-2010) e a aba Settings do launcher nativo do 2011 gravam no TOML ao lado do
// executavel. O desenho (linhas, grupos, duas colunas, barra de resumo, SALVAR) continua sendo o do page.cpp do COGBox.
// A leitura e a gravacao linha a linha do TOML seguem toml_kv / toml_set do launcher do SvR 2011 (MIT).
#pragma once
#include <map>
#include <string>
#include <vector>

namespace wwe {

// Abas do page.cpp WWE (mesma ordem dos rotulos): 0 Exibicao, 1 Graficos, 2 Controles, 3 Jogabilidade, 4 Audio.
struct Option {
    std::string key;                    // chave do TOML do port (ou "@backend": API grafica via Collection.ini)
    std::string label;                  // texto da linha (pt-BR)
    int tab = 0;
    int group = 0;                      // indice em groups(tab)
    std::vector<std::string> choices;   // rotulos (pt-BR)
    std::vector<std::string> values;    // valores TOML correspondentes, como escritos no arquivo
    std::string def;                    // valor quando a chave nao existe no arquivo (padrao do port)
    std::string tip;                    // dica (hover)
    int checkOn = -1;                   // >= 0: desenhada como caixa de selecao (o COGBox usa caixas para liga/desliga)
    std::string en;                     // nome original (ingles) no menu do port, mostrado na dica
    // Opcoes que o port grava em mais de uma chave (o 2011 grava, por exemplo, a resolucao de renderizacao em tres):
    // as chaves seguintes; cada item de values traz entao os valores de key e de extra separados por '|'.
    std::vector<std::string> extra;
};

struct Group { std::string heading; int column; };

const std::vector<Group> &groups(int tab);
// As opcoes que o port deste ano realmente le (vazio para outros anos).
std::vector<Option> options(int year, int tab);

// Estado por titulo: arquivo carregado + alteracoes pendentes (gravadas so no SALVAR, como no COGBox).
void load(int year, const std::string &toml, const std::string &backend);   // relê quando o arquivo muda
std::string value(int year, const Option &o);       // pendente, senao arquivo, senao padrao
int index(int year, const Option &o);               // indice da escolha (o mais proximo quando o valor e desconhecido)
void set(int year, const Option &o, int choice);
bool dirty(int year);
bool any_dirty();
// Grava as alteracoes pendentes. backendOut recebe a nova API grafica (default|d3d12|vulkan) quando ela mudou.
bool save(int year, std::string &error, std::string &backendOut);
void discard(int year);
std::string summary(int year);                     // a linha da barra inferior, como summary() do COGBox
std::string tip(const Option &o);                  // a dica com o nome original em ingles

// 2008-2010: as teclas do teclado como controle (F4 no jogo). Sao os cvars keybind_* do SDK rexglue
// (input/mnk/mnk_input_driver.cpp), gravados no topo do TOML como no SaveConfig do SDK: keybind_a = "Semicolon,Space".
struct KeyBind { const char *key, *en, *label, *def; };
const std::vector<KeyBind> &keybinds();
std::string key_value(int year, const KeyBind &k);                  // sem aspas; vazio = nenhuma tecla
void key_set(int year, const KeyBind &k, const std::string &value);  // pendente ate o SALVAR
bool keys_pending(int year);                                         // ha teclas alteradas a gravar

// TOML (subset dos ports): pares "chave = valor" no topo do arquivo, antes da primeira secao.
bool toml_read(const std::string &path, std::map<std::string, std::string> &out);
bool toml_write(const std::string &path, const std::map<std::string, std::string> &changes, std::string &error);

}  // namespace wwe
