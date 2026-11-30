# WWE SmackDown vs. Raw Collection 0.1.0 Early Access

A Collection oferece uma interface gráfica para organizar e iniciar os ports de PC de WWE SmackDown vs. Raw 2008, 2009, 2010 e 2011. O aplicativo principal é `WWECollection.exe`; `Collection.exe` acompanha o pacote como backend de configuração e inicialização.

O pacote não inclui ports, imagens de disco, XEX/XEXP, arquivos originais dos jogos, DLC, saves ou dados extraídos. Você precisa obter os ports e fornecer suas próprias mídias e arquivos de jogo, seguindo as instruções e licenças de cada projeto de origem.

## Instalação e primeira execução

1. Extraia o ZIP inteiro para uma pasta gravável fora de `Program Files` e de pastas sincronizadas.
2. Abra `WWECollection.exe`. O backend `Collection.exe` deve permanecer ao lado dele.
3. No carrossel, escolha o ano e abra **Configurações**.
4. Em **Sobre**, associe a pasta do port Windows x64 obtido diretamente do projeto correspondente. Para 2008–2010, indique também sua mídia local compatível. Para 2011, use a pasta preparada pelo projeto do port a partir de seus próprios arquivos.
5. Use **Jogar** quando o título aparecer como pronto. A detecção pode variar conforme a revisão do port e os arquivos fornecidos.

Não execute o aplicativo dentro do ZIP. A pasta precisa permitir gravação de configurações, logs e dados de perfil. Três DLLs do runtime Visual C++ são fornecidas ao lado dos executáveis, sob os termos de redistribuição da Microsoft listados em `THIRD_PARTY_NOTICES.md`.

## Interface e recursos

A interface gráfica completa apresenta o carrossel dos quatro jogos, seleção por mouse, teclado e controle, modo tela cheia e páginas para exibição, gráficos, controles, jogabilidade, áudio, perfis e saves, conteúdo e gerenciamento/diagnóstico. Os comandos são encaminhados ao backend e aos ports que você instalar.

As opções disponíveis dependem do jogo e da versão do port. Por exemplo, o port de 2008 informa que não oferece importação de DLC; alguns títulos podem expor funções diferentes. A Collection não implementa recursos que o port associado não oferece. O menu durante o jogo só é encaminhado quando a instalação do port contém a integração compatível; a interface da Collection não injeta um overlay próprio no jogo.

Não há capas nem fundos de jogo no ZIP. Sem imagens locais, a interface desenha cartas tipográficas no carrossel. Quando faltam capas, o launcher solicita as capas ao banco comunitário x360db (via GitHub) ao abrir, e novamente ao usar **GET BOX ART**. Os fundos não são baixados nesta versão; essas imagens não são redistribuídas por este pacote e suas condições de uso não foram verificadas pela Collection. Você também pode fornecer imagens próprias localmente.

A página **Sobre** inclui diagnóstico da sessão, gerenciamento de mídia/port e ações de atualização de ports por plano fornecido pelo usuário. Ferramentas nativas do 2011 só são abertas quando já existem na instalação local. Isso não torna tais ferramentas necessárias para iniciar o jogo.

## Compatibilidade e validação

O pacote é Windows x64 e foi compilado usando Windows SDK com alvo Windows 10.0.19045. O ambiente informado pelo criador para os testes do projeto é AMD Ryzen 7 2700 (8 núcleos/16 threads), NVIDIA GeForce GTX 1060 6 GB e 8 GB de RAM. Esses dados identificam o computador de teste; não são requisitos mínimos ou recomendados oficiais.

A revisão desta versão validou a compilação do frontend e backend, carrossel dos quatro anos, oito páginas, perfis, mouse, teclado, controle virtual e tela cheia. Em cópias isoladas dos quatro ports, a interface iniciou o executável de cada jogo; após fechar cada janela, a sessão retornou ao launcher. Não houve interação dentro dos jogos, portanto isso valida inicialização e retorno, não gameplay. Compatibilidade de jogo depende da versão do port e da mídia fornecidos pelo usuário. Este ensaio não validou gameplay, gravação/importação de saves, DLC, mods, atualizações de ports ou ferramentas auxiliares que alterem arquivos. Faça backup dos seus dados antes de usar funções de gravação oferecidas pelos ports. O manifesto SHA-256 do pacote é `SHA256SUMS.csv`. Consulte `CHANGELOG.md` e `LEGAL.md` para limitações e avisos.

## Desenvolvimento assistido por IA

O projeto foi conduzido por uma pessoa sem formação ou conhecimentos prévios de programação. O ChatGPT auxiliou no planejamento e na elaboração de instruções; o OpenAI Codex executou alterações de código; o Claude (Anthropic) auxiliou na revisão do estado do projeto, da documentação e da preparação da publicação. O criador definiu os objetivos, avaliou os resultados e aprovou as alterações incorporadas. Esta descrição não afirma que o criador escreveu pessoalmente todo o código ou revisou individualmente cada linha.

## Créditos e licenças

Consulte `CREDITS.md`, `LICENSE`, `LEGAL.md` e `THIRD_PARTY_NOTICES.md`. A interface adapta código do COGBox sob MIT, junto de componentes com licenças próprias. A Collection não é afiliada, patrocinada ou endossada pela WWE, THQ, Yuke's ou Microsoft.