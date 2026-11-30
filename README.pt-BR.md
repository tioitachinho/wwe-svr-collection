# WWE SmackDown vs. Raw Collection 0.1.0 Early Access

A Collection reúne em uma única interface os ports de PC de WWE SmackDown vs. Raw 2008, 2009, 2010 e 2011. O aplicativo principal é `WWECollection.exe`; `Collection.exe` acompanha o pacote como backend de configuração e inicialização.

**Você fornece somente a ISO de cada jogo.** Os quatro ports já vêm na pasta `ports/`, copiados das releases Windows oficiais de cada projeto. Única exceção: o 2011 vem sem os arquivos NVIDIA DLSS (veja abaixo). O pacote não inclui imagens de disco, XEX/XEXP, arquivos dos jogos, DLC, saves, mods nem dados extraídos.

## Instalação e primeira execução

1. Extraia o ZIP inteiro para uma pasta gravável fora de `Program Files` e de pastas sincronizadas (OneDrive, Dropbox etc.).
2. Abra `WWECollection.exe`. A Collection encontra sozinha os ports em `ports/2008`, `ports/2009`, `ports/2010` e `ports/2011`.
3. Arraste a ISO do jogo para a janela (ou use **Configurações > Conteúdo > Escolher a ISO...**; no 2011, **Instalar a ISO...**).
   - **2008, 2009 e 2010** leem a ISO diretamente. A ISO fica onde está e é apenas lida.
   - **2011** precisa de uma extração única: ao soltar a ISO, confirme **Instalar**. O instalador original do port copia o disco (cerca de 5,3 GB) para `ports/2011`. Depois disso a ISO não é mais necessária.
4. Use **Jogar** quando o título aparecer como pronto.

A Collection reconhece o jogo pela ISO e recusa títulos ou edições diferentes das que os ports aceitam (edição EUA/Europa). Três DLLs do runtime Visual C++ acompanham os executáveis, sob os termos de redistribuição da Microsoft listados em `THIRD_PARTY_NOTICES.md`.

## Interface e configurações

A interface segue o layout do COGBox: carrossel dos quatro jogos, mouse, teclado e controle, tela cheia (F11) e páginas de configuração por jogo. As páginas **Exibição, Gráficos, Controles, Jogabilidade e Áudio** mostram somente as opções que cada port realmente lê — as mesmas do menu F1 dentro do jogo (2008–2010) e da aba Settings do launcher do 2011. Elas são gravadas no arquivo `svr<ano>.toml` do port quando você clica em **SALVAR** (ou em **Jogar**). Opções que o port não oferece não aparecem.

**Perfis e saves** cria backups e restaura saves; **Conteúdo** cadastra a ISO, importa DLC (2009–2011) e abre as ferramentas nativas do 2011 (Mod Maker, músicas, filmes de entrada); **Sobre** mostra versões, créditos, licenças, o código-fonte de cada port, a atualização de ports e o diagnóstico da sessão. Conquistas, Social e Fabricator do COGBox não existem aqui: são serviços dos jogos Gears of War.

Não há capas nem fundos de jogo no ZIP. Quando faltam capas, o launcher as solicita ao banco comunitário x360db (via GitHub) ao abrir e ao usar **BAIXAR CAPAS**. Os fundos não são baixados nesta versão. Você pode soltar uma imagem sua na janela para trocar a capa do jogo selecionado.

## Atualizações

- Na pasta da coleção, `powershell -NoProfile -ExecutionPolicy Bypass -File .\Update-Collection.ps1 -Package <zip> -Sha256 <hash>` atualiza a Collection e os programas dos ports listados no manifesto do novo pacote. Ele preserva a ISO, a extração do 2011, saves, DLC, mods, músicas, a configuração de cada port (`svr<ano>.toml`), `covers/`, `Collection.ini` e `WWECollection.ini`. Guarda uma cópia do que substituir em `update-backups/`; o mesmo comando com `-Rollback` no lugar de `-Package` e `-Sha256` desfaz a última atualização.
- `Update-Ports.ps1` continua disponível para atualizações de ports por plano JSON.
- Feche a Collection e os jogos antes de atualizar.

## Ports incluídos

| Jogo | Port | Licença | Código-fonte (commit exato) |
| --- | --- | --- | --- |
| 2008 | SVR2008-NATIVE v2.2.1, de nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2008-RECOMP @ `92e93446954e5cbe15ffeb7f46f11f85dbc92dc2` |
| 2009 | SVR2009-NATIVE v3.0, de nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2009-RECOMP @ `cafdb13638ddaa293cfb75cdfea8919ff89f0b51` |
| 2010 | SVR2010-NATIVE v2.2.1, de nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2010-RECOMP @ `ad9af9c30dfc560076f8d4398729337a4ac5af0c` |
| 2011 | SvR2011-PC v2.2.6, de KaikoClanworth1 e contribuidores | MIT, com componentes LGPL-2.1 e de terceiros | github.com/KaikoClanworth1/wwe-svr2011-pc @ `bc033bc4cff8a5c7bee385f954c78a279d4d2fb6` |

Cada pasta `ports/<ano>` traz as licenças e avisos da própria release e um `SOURCE.txt` com a oferta de código-fonte. Pedidos de código-fonte: <<CONTATO-OFERTA-FONTE>>. O Android, os Bundled Mods e os arquivos NVIDIA DLSS (`nvngx_dlss.dll` e sua licença) do 2011 ficam de fora do pacote; por isso o `release_files.txt` do 2011 vem sem as linhas desses arquivos, para o launcher nativo não tentar baixá-los. Se você tem uma placa NVIDIA compatível e quer DLSS no 2011, coloque o seu próprio `nvngx_dlss.dll` em `ports/2011`: o port só oferece DLSS quando o arquivo está lá.

## Compatibilidade e validação

O pacote é Windows x64, compilado com o Windows SDK. O computador de teste do criador é AMD Ryzen 7 2700, NVIDIA GeForce GTX 1060 6 GB e 8 GB de RAM; isso não é requisito oficial.

Os testes desta versão estão resumidos em `CHANGELOG.md`. Eles cobrem a abertura de cada jogo e o retorno ao launcher em cópias isoladas, não gameplay completo. Faça backup dos seus saves antes de usar funções que gravam dados. O manifesto SHA-256 do pacote é `SHA256SUMS.csv`.

## Desenvolvimento assistido por IA

O projeto foi conduzido por uma pessoa sem formação ou conhecimentos prévios de programação. O ChatGPT auxiliou no planejamento e na elaboração de instruções; o OpenAI Codex executou alterações de código; o Claude (Anthropic) revisou o estado do projeto e a documentação e executou as alterações de código e de empacotamento do refino da versão 0.1.0. O criador definiu os objetivos, avaliou os resultados e aprovou as alterações incorporadas. Esta descrição não afirma que o criador escreveu pessoalmente todo o código ou revisou individualmente cada linha.

## Créditos e licenças

Consulte `CREDITS.md`, `LICENSE`, `LEGAL.md` e `THIRD_PARTY_NOTICES.md`. A interface adapta código do COGBox, de Shagg, sob MIT. A Collection não é afiliada, patrocinada ou endossada pela WWE, THQ, Yuke's ou Microsoft.
