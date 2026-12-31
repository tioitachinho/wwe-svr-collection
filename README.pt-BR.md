# WWE SmackDown vs. Raw Collection 0.1.5 Early Access

A Collection reúne em uma única interface os ports de PC de WWE SmackDown vs. Raw 2007, 2008, 2009, 2010 e 2011. O aplicativo principal é `WWECollection.exe`; `Collection.exe` acompanha o pacote como backend de configuração e inicialização.

**Você fornece somente a ISO de cada jogo.** Os cinco ports já vêm no pacote (o do 2007 vem na pasta `port-2007/` e vai para `ports/2007` quando a Collection abre pela primeira vez), copiados das releases Windows oficiais de cada projeto. Única exceção: o 2011 vem sem os arquivos NVIDIA DLSS (veja abaixo). O pacote não inclui imagens de disco, XEX/XEXP, arquivos dos jogos, DLC, saves, mods nem dados extraídos.

## Instalação e primeira execução

1. Extraia o ZIP inteiro para uma pasta gravável fora de `Program Files` e de pastas sincronizadas (OneDrive, Dropbox etc.).
2. Abra `WWECollection.exe`. A Collection encontra sozinha os ports em `ports/2007`, `ports/2008`, `ports/2009`, `ports/2010` e `ports/2011`.
3. Arraste a ISO do jogo para a janela (ou use **Configurações > Conteúdo > Escolher a ISO...**; no 2011, **Instalar a ISO...**).
   - **2007, 2008, 2009 e 2010** leem a ISO diretamente. A ISO fica onde está e é apenas lida.
   - **2011** precisa de uma extração única: ao soltar a ISO, confirme **Instalar**. O instalador original do port copia o disco (cerca de 5,3 GB) para `ports/2011`. Depois disso a ISO não é mais necessária.
4. Use **Jogar** quando o título aparecer como pronto.

A Collection reconhece o jogo pela ISO e recusa títulos ou edições diferentes das que os ports aceitam. Use somente a edição Xbox 360 EUA/Europa, feita da sua própria cópia; outras edições, regiões e plataformas não funcionam:

| Jogo | Edição | Title ID | Media ID | Tamanho |
|---|---|---|---|---|
| SmackDown vs. Raw 2007 | Xbox 360, EUA/Europa | `545107E0` | `31981C72` | cerca de 7,8 GB |
| SmackDown vs. Raw 2008 | Xbox 360, EUA/Europa | `5451080B` | `5E35F037` | cerca de 7,8 GB |
| SmackDown vs. Raw 2009 | Xbox 360, EUA/Europa | `54510826` | `7AFA4596` | cerca de 7,3 GB |
| SmackDown vs. Raw 2010 | Xbox 360, EUA/Europa | `54510844` | `518DE415` | cerca de 7,3 GB |
| SmackDown vs. Raw 2011 | Xbox 360, EUA/Europa | `5451085D` | não informado pelo port | não informado pelo port |

Detalhes em [Qual ISO usar](README.md#qual-iso-usar--which-iso-to-use). Três DLLs do runtime Visual C++ acompanham os executáveis, sob os termos de redistribuição da Microsoft listados em `THIRD_PARTY_NOTICES.md`.

## Interface e configurações

A interface tem visual próprio, com código baseado no COGBox: os cinco jogos em fileira na biblioteca, mouse, teclado e controle, tela cheia (F11) e páginas de configuração por jogo. As páginas **Exibição, Gráficos, Controles, Jogabilidade e Áudio** mostram somente as opções que cada port realmente lê — as mesmas do menu F1 dentro do jogo (2007–2010) e da aba Settings do launcher do 2011. Elas são gravadas no arquivo `svr<ano>.toml` do port quando você clica em **SALVAR** (ou em **Jogar**). Opções que o port não oferece não aparecem.

**Durante o jogo, F1** abre por cima do jogo o painel de configurações da Collection, nos cinco títulos (Back + Start, ou Share + Start, no controle também). O botão **SAIR DO JOGO** fecha o jogo e volta para a biblioteca. Com o jogo aberto, o launcher fica escondido e volta sozinho quando o jogo fecha. No 2011, o menu Online do port passa para o F3, e a tela "Report a problem" do F12 fica desativada: para relatar um problema, use **Relatar um problema do port** na aba Conteúdo, que abre a página de Issues do GitHub do port. No 2007, no 2009 e no 2010, **F5** abre a lista de mods do port, para ligar ou desligar cada um.

**Perfis e saves** cria backups e restaura saves. Os perfis são criados, trocados e excluídos na placa do jogador, no alto da biblioteca; excluir pede confirmação e move a pasta do perfil para `_old-files`. **Conteúdo** cadastra a ISO (ou procura as ISOs numa pasta), importa DLC (2009–2011), abre as ferramentas nativas do 2011 (Mod Maker, músicas, filmes de entrada) e reúne tudo do port de cada jogo: versão instalada, atualização, novidades da versão mais recente com a data de lançamento e o botão de relatar problema. **Sobre** mostra versões, créditos, licenças, o idioma da interface (português ou inglês), a atualização da própria Collection (versão, procurar agora, novidades da versão mais recente com a data) e o botão **Relatar um problema do launcher**, que abre a página de Issues do GitHub da Collection. Cada botão mostra uma dica com a sua função ao passar o mouse. Conquistas, Social e Fabricator do COGBox não existem aqui: são serviços dos jogos Gears of War.

**Capas e fundos.** O ZIP não traz capas nem fundos, e nada é baixado sozinho. Depois de adicionar a ISO de um jogo, escolha-o no carrossel e clique em **BAIXAR CAPAS**: o launcher baixa a capa e o fundo desse jogo, primeiro das artes restauradas publicadas na release `artes` deste projeto no GitHub; se não houver, do LaunchBox Games Database e do banco comunitário x360db. Você pode soltar uma imagem sua na janela para trocar a capa do jogo selecionado.

**Tradução do 2007, do 2009 e do 2010 (opcional).** Em **Configurações > Conteúdo > Instalar tradução**, a Collection monta os textos em português do jogo escolhido no seu PC, a partir da sua ISO, e os põe na pasta de mods do port (cerca de 450 MB no 2007, 220 MB no 2009 e 360 MB no 2010). O pacote não traz arquivos do jogo, só os textos em português, o desenho das palavras dos letreiros e as instruções de montagem (`traducao/ptbr-<ano>.wpt`); o fundo dos letreiros vem da sua ISO. **O português substitui o italiano:** com a tradução instalada, o italiano deixa de aparecer na lista de idiomas e o lugar dele vira "Português (tradução)". O inglês e os outros idiomas continuam iguais, e **Remover tradução** traz o italiano de volta. Se o 2009 já estava em português na 0.1.3, use **Remover tradução** e **Instalar tradução** uma vez para receber as correções da 0.1.4. O 2008 e o 2011 ainda não têm tradução.

**Encontrou uma palavra em italiano ou inglês?** Com o jogo em português, isso é uma falha da tradução: relate em **Configurações > Conteúdo > Relatar erro da tradução** ou em https://github.com/tioitachinho/wwe-svr-collection/issues, dizendo em que jogo e em que tela apareceu e, se puder, com uma imagem. Não precisa relatar nomes próprios (lutadores, golpes, eventos, títulos, tipos de luta), logos e nomes oficiais, que ficam no original de propósito, nem as vozes, que continuam em inglês. Relate aqui, e não ao autor do port: a tradução é deste projeto.

**Limites conhecidos da tradução.** No 2007, se você deixar o jogo parado na tela de título, a demonstração automática fecha o jogo quando o idioma é o italiano ou o português; isso já acontece com o italiano do disco, sem a tradução, e não acontece nas lutas. Com um controle de PlayStation, alguns avisos de luta que têm o botão desenhado na própria imagem mostram os botões do Xbox, porque o port só troca as imagens originais do disco.

**Música.** O botão **MÚSICA** (ou a tecla M) liga e desliga a música do menu, como no COGBox. A música é lida da sua própria cópia do jogo: as faixas da trilha do 2007, 2008, 2009 e 2010 vêm da ISO, decodificadas pelo FFmpeg que acompanha o pacote, e as 19 músicas do menu do 2011 vêm da instalação do 2011, pelo vgmstream que o próprio port traz. Sem a ISO cadastrada, nada toca.

## Atualizações

- **Ports:** a Collection avisa quando o autor publica uma versão nova de um port. O botão vermelho **ATUALIZAR PORT** no alto da biblioteca, ou **Atualizar port** em **Configurações > Conteúdo**, baixa a versão do GitHub do autor, confere o arquivo e troca só os programas do port, com volta automática se algo falhar.
- **Collection:** quando sai uma versão nova, o botão vermelho **ATUALIZAR PARA** aparece no alto da biblioteca: um clique baixa, confere e instala, e a Collection fecha e abre de novo sozinha. Em **Configurações > Sobre** também dá para escolher o ZIP de uma versão nova para atualizar, ou desfazer a última atualização. O mesmo pode ser feito na pasta da coleção com `powershell -NoProfile -ExecutionPolicy Bypass -File .\Update-Collection.ps1 -Package <zip> -Sha256 <hash>` (e `-Rollback` para desfazer). A atualização preserva a ISO, a extração do 2011, saves, DLC, mods, músicas, a configuração de cada port (`svr<ano>.toml`), os ports que você já atualizou, `covers/`, `Collection.ini` e `WWECollection.ini`, e guarda uma cópia do que substituir em `update-backups/`.
- Feche a Collection e os jogos antes de atualizar.

## Ports incluídos

| Jogo | Port | Licença | Código-fonte (commit exato) |
| --- | --- | --- | --- |
| 2007 | SVR2007-NATIVE v3.2, de nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2007-RECOMP @ `4d6ab222614666856c2958b0b7bda3c61ad5de04` |
| 2008 | SVR2008-NATIVE v3.2, de nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2008-RECOMP @ `aeb3ebd00fd5320c22e43ceddbf9623c997fa59d` |
| 2009 | SVR2009-NATIVE v4.2, de nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2009-RECOMP @ `ed23ae7171a990a613983a9aa3c6850d78e077c5` |
| 2010 | SVR2010-NATIVE v3.3, de nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2010-RECOMP @ `e9e8bc622f21cf0232bdbc8b65458a71bea022fc` |
| 2011 | SvR2011-PC v2.2.9, de KaikoClanworth1 e contribuidores | MIT, com componentes LGPL-2.1 e de terceiros | github.com/KaikoClanworth1/wwe-svr2011-pc @ `f57cdce4f555dae93e02ddb89546913ecd63e36a` |

Cada pasta `ports/<ano>` traz as licenças e avisos da própria release e um `SOURCE.txt` com a oferta de código-fonte. Pedidos de código-fonte: https://github.com/tioitachinho/wwe-svr-collection/issues. O Android, os Bundled Mods e os arquivos NVIDIA DLSS (`nvngx_dlss.dll` e sua licença) do 2011 ficam de fora do pacote; por isso o `release_files.txt` do 2011 vem sem as linhas desses arquivos, para o launcher nativo não tentar baixá-los. Se você tem uma placa NVIDIA compatível e quer DLSS no 2011, coloque o seu próprio `nvngx_dlss.dll` em `ports/2011`: o port só oferece DLSS quando o arquivo está lá.

## Compatibilidade e validação

O pacote é Windows x64, compilado com o Windows SDK. O computador de teste do criador é AMD Ryzen 7 2700, NVIDIA GeForce GTX 1060 6 GB e 8 GB de RAM; isso não é requisito oficial.

Os testes desta versão estão resumidos em `CHANGELOG.md`. Eles não cobrem gameplay completo. Faça backup dos seus saves antes de usar funções que gravam dados. O manifesto SHA-256 do pacote é `SHA256SUMS.csv`.

## Desenvolvimento assistido por IA

O projeto foi conduzido por uma pessoa sem formação ou conhecimentos prévios de programação. O ChatGPT auxiliou no planejamento e na elaboração de instruções; o OpenAI Codex executou alterações de código; o Claude (Anthropic) revisou o estado do projeto e a documentação e executou as alterações de código e de empacotamento a partir da versão 0.1.0. O criador definiu os objetivos, avaliou os resultados e aprovou as alterações incorporadas. Esta descrição não afirma que o criador escreveu pessoalmente todo o código ou revisou individualmente cada linha.

## Créditos e licenças

Consulte `CREDITS.md`, `LICENSE`, `LEGAL.md` e `THIRD_PARTY_NOTICES.md`. O visual é próprio da WWE Collection e o código da interface é baseado no COGBox, de Shagg, sob MIT. A Collection não é afiliada, patrocinada ou endossada pela WWE, THQ, Yuke's ou Microsoft.
