# Diário de bordo

## Missão M01
- Integrantes: Fernando Naum e Eduardo Guimarães.
- Objetivo: implementar as funções de criação e destruição de músicas.
- O que implementamos: `musica_criar` e `musica_destruir`.
- Decisão técnica e justificativa: implementar as funções de criação e destruição da estrutura de música, garantindo que a memória alocada durante sua criação fosse liberada corretamente ao final de sua utilização.
- Testes realizados: criação de música, conferência dos campos, argumentos nulos, textos maiores que os vetores e destruição de carga nula.
- Resultado: todos os testes executados passaram.
- Próxima ação: iniciar a implementação dos contratos da Lista Simplesmente Encadeada na M02.

## Missão M02
- Integrantes e papéis: Fernando Naum: implementação e testes; Eduardo Guimarães: relatório dos resultados.
- Objetivo: instalar o pacote incremental da M02 sem sobrescrever arquivos existentes e implementar os contratos iniciais da LSE.
- O que implementamos: `lse_criar`, `lse_tamanho`, `lse_primeiro` e `lse_destruir`.
- Decisão técnica e justificativa: preservar os arquivos originais do projeto e implementar as funções diretamente em `src/lse.c`. Utilizamos Git em um repositório compartilhado para manter o histórico e permitir que a dupla trabalhasse sobre a mesma versão.
- Problema encontrado e solução: o teste inicial apresentou falha na criação da lista. Após analisar o contrato e os testes, implementamos as funções necessárias e corrigimos o tratamento de lista nula em `lse_tamanho`.
- Evidências de testes: comando `make -f missoes/M02/Makefile.incremental test_m02`. Resultado final: `M02: teste de contrato passou`. Detalhes em `docs/relatorio-testes.md`.
- Próxima ação: implementar inserção no início, percurso por callback e destruição com callback opcional na M03.

## Missão M03
- Integrantes e papéis: Fernando Naum e Eduardo Guimarães.
- Objetivo: implementar a inserção no início, o percurso por callback e a destruição da lista com callback opcional.
- O que implementamos: `lse_inserir_inicio`, `lse_percorrer` e `lse_destruir`.
- Decisão técnica e justificativa: manter a estrutura interna `t_elem` em `src/lse.c` e utilizar callbacks para permitir o percurso dos elementos e a liberação opcional das cargas armazenadas.
- Problema encontrado e solução: ajustamos as declarações e a utilização do callback de percurso, além de corrigir os testes incrementais da missão.
- Evidências de testes: comando `make -f missoes/M03/Makefile.incremental test_m03`. Resultado: `M03: todos os testes passaram`.
- Próxima ação: implementar inserção no final, busca e remoção de elementos na M04.

## Missão M04
- Integrantes e papéis: Fernando Naum e Eduardo Guimarães.
- Objetivo: implementar operações de inserção no final, busca e remoção de elementos na Lista Simplesmente Encadeada.
- O que implementamos: `lse_inserir_fim`, `lse_buscar`, `lse_remover` e `lse_remover_inicio`.
- Decisão técnica e justificativa: utilizar callback comparador para permitir operações com diferentes tipos de carga. As funções de remoção liberam somente os nós, preservando a responsabilidade sobre as cargas armazenadas.
- Problema encontrado e solução: corrigimos a lógica de remoção, o tratamento de listas vazias e os argumentos inválidos. Também ampliamos os testes para verificar remoções da cabeça, do meio, da cauda, de elemento único e de duplicatas.
- Evidências de testes: comando `make -f missoes/M04/Makefile.incremental test_m04`. Resultado final: `M04: todos os testes passaram`. Foram verificados os cenários de lista vazia, remoção da cabeça, do meio, da cauda, de elemento único e de elementos duplicados.

## Missão M05
- Integrantes e papéis: Fernando Naum: relatório dos resultados; Eduardo Guimarães: implementação e testes.
- Objetivo: implementar a operação de inserção ordenada na Lista Simplesmente Encadeada.
- O que implementamos: `lse_inserir_ordenado`.
- Decisão técnica e justificativa: utilizar callback comparador para determinar a posição correta de inserção, permitindo operações com diferentes tipos de carga e preservando a ordem de chegada dos elementos com valores iguais.
- Problema encontrado e solução: a inserção ordenada exige o tratamento de diferentes posições da lista. Utilizamos os ponteiros `ant` e `cam` para realizar o encadeamento correto dos nós nos casos de inserção em lista vazia, início, meio e fim.
- Evidências de testes: comando `make -f missoes/M05/Makefile.incremental test_m05`. Resultado final: `M05: todos os testes passaram`. Foram verificados os cenários de inserção em lista vazia, início, meio, fim, elementos duplicados e argumentos inválidos. Os testes das missões M03 e M04 também passaram.
- Próxima ação: aguardar a M06.

## Missão M06
- Integrantes e papéis: Eduardo Guimarães: implementação e testes; Fernando Naum: relatório dos resultados.
- Objetivo: implementar o TAD Pilha genérico (LIFO) por composição, reutilizando a Lista Simplesmente Encadeada.
- O que implementamos: `pilha_criar`, `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo` e `pilha_destruir`, além de um teste próprio de intercalação de operações (`intercalacao`) em `missoes/M06/test_m06.c`.
- Decisão técnica e justificativa: a pilha não possui encadeamento próprio e delega à interface pública da LSE: `pilha_empilhar` usa `lse_inserir_inicio`, `pilha_desempilhar` usa `lse_remover_inicio` e `pilha_topo` usa `lse_primeiro`. O topo da pilha corresponde ao início da lista. Mantivemos o campo `altura`, definido em aula, atualizado em `pilha_empilhar` (somente quando a lista confirma o sucesso) e em `pilha_desempilhar`.
- Problema encontrado e solução: (1) `pilha_vazia` era usada antes de ser declarada, o que impedia a compilação; a função foi movida para antes do primeiro uso. (2) `pilha_destruir` retornava valor em função `void`, usava um laço que chamava o callback mesmo quando `NULL` e não liberava a própria pilha; passou a repassar o callback para `lse_destruir` e a chamar `free(p)`. (3) `pilha_criar` não tratava falhas de alocação; agora libera a pilha se `lse_criar` falhar. (4) `altura` não era atualizada ao empilhar, o que fazia a destruição liberar menos cargas que o esperado.
- Evidências de testes: comando `make -f missoes/M06/Makefile.incremental test_m06`. Resultado: `M06: todos os testes passaram`. O teste próprio `intercalacao` empilha A, B e C, consulta o topo, desempilha, empilha D e confere a ordem de saída restante (D, B, A), o esvaziamento e o reuso da pilha. Testes das missões M02 a M05 também passaram. Detalhes em `docs/relatorio-testes.md`.
- Próxima ação: usar duas pilhas independentes no controlador Player (M07).


## Missão M07
- Integrantes e papéis: Fernando Naum: relatório dos resultados; Eduardo Guimarães: implementação e testes.
- Objetivo: implementar o TAD Player com histórico e navegação entre músicas.
- O que implementamos: `player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual` e `player_destruir`.
- Decisão técnica e justificativa: utilizar duas pilhas independentes, uma para o histórico e outra para o avanço. O player armazena referências às músicas, sem assumir sua propriedade.
- Problema encontrado e solução: foi necessário garantir que a navegação transferisse as músicas entre as pilhas sem perder referências. Também foi tratado o caso de reproduzir novamente a mesma música, sem alterar o estado do player.
- Evidências de testes: comando `make -f missoes/M07/Makefile.incremental test_m07`. Resultado: `M07: todos os testes passaram`.
- Próxima ação: atualizar o relatório de testes e revisar a documentação da missão.

## Missão M08
- Integrantes e papéis: Fernando Naum: relatório dos resultados; Eduardo Guimarães: implementação e testes.
- Objetivo: implementar o TAD Fila utilizando a Lista Simplesmente Encadeada e otimizar a inserção no final da LSE.
- O que implementamos: `fila_criar`, `fila_enfileirar`, `fila_desenfileirar`, `fila_frente`, `fila_destruir` e a otimização da LSE com o ponteiro `fim`.
- Decisão técnica e justificativa: utilizar composição, mantendo uma LSE dentro da Fila. A fila delega suas operações às funções da lista, preservando a política FIFO. O ponteiro `fim` permite inserir diretamente no último nó.
- Problemas encontrados e soluções: identificamos que a estrutura `t_lse` já estava definida em `include/lse.h`, evitando duplicar sua declaração em `src/lse.c`. Também revisamos as operações de inserção e remoção para manter o ponteiro `fim` atualizado.
- Evidências de testes: `make -f missoes/M08/Makefile.incremental test_m08`, com resultado `M08: testes aprovados`. Os testes das missões M02 a M07 também passaram após a otimização.
- Teste geral: `make test`. Resultado: `test_musica: OK`, `test_lse: OK`, `test_pilha: OK` e `test_fila: OK`.
- Complexidade: `lse_inserir_fim` e `fila_enfileirar` passaram de O(n) para O(1). As demais complexidades foram preservadas.
- Próxima ação: integrar a Fila ao controlador Player na M09.

## Missão M09
- Integrantes e papéis: Fernando Naum: relatório dos resultados; Eduardo Guimarães: implementação e testes.
- Objetivo: integrar o TAD Fila ao controlador Player, permitindo o enfileiramento e a reprodução de músicas, preservando a independência entre a fila de reprodução e as pilhas de histórico e avanço.
- O que implementamos: `player_enfileirar`, `player_proxima` e `player_proximo`, além da atualização das funções `player_criar` e `player_destruir`.
- Decisão técnica e justificativa: utilizar composição, adicionando o campo privado `t_fila *fila` à estrutura do player. Reutilizamos as funções públicas do TAD Fila e a função `player_reproduzir`, implementada na M07. A música é retirada da fila somente após o sucesso da reprodução, evitando a perda de referências em caso de falha de alocação.
- Problemas encontrados e soluções: (1) a implementação de `player_proxima` apresentava incompatibilidade com a assinatura declarada em `player.h`; corrigimos adicionando o qualificador `const` ao parâmetro. (2) o Makefile incremental da M07 não incluía as dependências do TAD Fila; acrescentamos `src/fila.c` e `include/fila.h`, permitindo a execução dos testes de regressão.
- Evidências de testes: comando `make test_missoes`, com resultado `M09: testes aprovados`. Os testes das missões M02 a M08 também passaram, sem avisos nas novas compilações. Foram verificados os cenários de integração da fila com o player, ordem FIFO, duplicatas, fila vazia e independência entre as operações de navegação. A execução foi interrompida na M10, pois o módulo de persistência ainda não foi implementado.
- Tratamento de falhas: analisamos a preservação da fila e do estado do player em caso de falha de alocação. A análise foi realizada por inspeção do código, sem simulação experimental dessas falhas.
- Complexidade: `player_enfileirar` e `player_proxima` possuem custo O(1). A função `player_proximo` possui custo O(k+1), sendo k a quantidade de elementos removidos da pilha de avanço.
- Próxima ação: implementação do módulo de persistência na M10.

## Missão M10 
- Integrantes e papéis: Fernando Naum: implementação, testes e documentação.
- Objetivo: implementar a persistência da biblioteca de músicas, permitindo salvar os dados em arquivo textual e recuperá-los em outra execução do programa.
- O que implementamos: criação de `include/persistencia.h` e `src/persistencia.c`, com as funções `biblioteca_salvar` e `biblioteca_carregar`.
- Decisão técnica e justificativa: utilizar um arquivo textual com os campos ID, título, artista e duração, separados por ponto e vírgula. A LSE permanece genérica e o módulo de persistência utiliza sua interface pública, sem acessar os nós internos. O percurso é realizado por callbacks.
- Salvamento: os registros são validados antes da abertura do arquivo. Depois, as músicas são gravadas com `fprintf`, verificando os erros de escrita e fechamento.
- Carregamento: a leitura utiliza `fgetc` para detectar linhas longas e caracteres NUL. Os campos são separados e validados, os números são convertidos com `strtol` e as músicas são reconstruídas com `musica_criar`. A inserção no final preserva a ordem original.
- Tratamento de erros: em caso de registro inválido, falha de leitura ou inserção, a lista parcial é destruída e as músicas alocadas são liberadas. O arquivo é fechado nos caminhos aplicáveis.
- Gerenciamento de memória: a biblioteca carregada passa a ser proprietária das músicas reconstruídas. Em caso de falha, a lista parcial e as músicas alocadas são liberadas. No salvamento, a biblioteca original permanece inalterada.
- Evidências de testes: `make test_m10`. Resultado: `M10: testes passaram`.
- Teste adicional: criado `tests/test_persistencia_extra.c`, verificando ID mínimo de int, duração máxima de int e campos textuais com 79 caracteres. Resultado: teste adicional aprovado.
- Demonstração prática: foram criados `tests/demo_salvar.c` e `tests/demo_carregar.c`. Na primeira execução, três músicas foram salvas em `data/biblioteca.txt`. Na segunda execução, a biblioteca foi recuperada com as três músicas, preservando ordem e campos.
- Complexidade: salvamento O(n), carregamento O(n) e destruição da lista parcial O(n), considerando campos de tamanho limitado. Memória auxiliar O(1), além da lista reconstruída.
- Limitação técnica: o contexto utilizado pelos callbacks é estático, tornando a implementação sequencial, não reentrante e não thread-safe.

## Missão M11

- Integrantes: Fernando Naum: relatório dos resultados; Eduardo Guimarães: implementação e testes.
- Objetivo: validar a integração entre a biblioteca, o Player, as estruturas de Pilha e Fila e o módulo de persistência.
- O que implementamos: criação de `missoes/M11/test_m11.c`, com testes de integração das operações do Player e da persistência da biblioteca.
- Decisão técnica e justificativa: utilizar as interfaces públicas dos TADs, verificando o comportamento conjunto dos módulos sem acessar suas representações internas.
- Evidências de testes: `make test_missoes`, com aprovação das missões M02 a M11.
- Teste com sanitizadores: `make test_m11_san`, com aprovação da integração e sem erros reportados pelo AddressSanitizer e UndefinedBehaviorSanitizer.
- Teste manual: foi verificado que uma tentativa de carregar um arquivo inválido não substitui a biblioteca que já estava carregada na memória.
- Problema encontrado e solução: inicialmente, o cadastro impedia músicas com IDs repetidos. Após revisar os enunciados M10 e M11, identificamos que a unicidade dos IDs não era exigida. Removemos essa restrição e implementamos a seleção por ID e número da ocorrência.
- Decisão técnica: a ocorrência é contada conforme a ordem das músicas na biblioteca. Criamos a função auxiliar `selecionar_musica` para reutilizar a lógica nas operações de busca, reprodução e enfileiramento, sem modificar a interface da LSE.
- Compatibilidade: a biblioteca continua preservando a ordem e as duplicatas durante a persistência.
- Resultado: integração aprovada.