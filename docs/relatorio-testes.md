# Relatório de testes

## 1. Testes realizados

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | `musica_criar` e `musica_destruir` | Criar música com dados válidos e depois destruí-la | Ponteiro válido, campos armazenados corretamente e destruição sem erro | `test_musica: OK` | Aprovado |
| T02 | M02 | `lse_criar` | Criar lista nova (teste inicial) | Ponteiro não nulo | Assertion `l != NULL` falhou; programa abortado | Falha inicial registrada |
| T03 | M02 | `lse_tamanho` | Lista recém-criada | Retorna 0 | Verificado na execução final; passou | Aprovado |
| T04 | M02 | `lse_primeiro` | Lista vazia | Retorna NULL | Verificado na execução final; passou | Aprovado |
| T05 | M02 | `lse_destruir` | Lista vazia | Chamada sem erro | Verificado na execução final; passou | Aprovado |
| T06 | M02 | Contratos da LSE | Lista nula e lista vazia | Retornos conforme contrato | Testes de contrato passaram | Aprovado |
| T07 | M03 | `lse_inserir_inicio` | Inserção de três inteiros | Elementos encadeados na ordem correta | Teste passou | Aprovado |
| T08 | M03 | `lse_percorrer` | Percorrer lista com três elementos | Visitar elementos na ordem esperada | Teste passou | Aprovado |
| T09 | M03 | Carga genérica | Inserção de string e inteiro | Armazenar diferentes tipos de carga | Teste passou | Aprovado |
| T10 | M03 | `lse_destruir` | Destruição com callback | Liberar as cargas utilizando callback | Duas cargas destruídas corretamente | Aprovado |
| T11 | M04 | `lse_inserir_fim` | Inserção de três elementos | Manter a ordem de inserção | Teste passou | Aprovado |
| T12 | M04 | `lse_buscar` | Elementos presentes e ausentes | Retornar carga encontrada ou NULL | Teste passou | Aprovado |
| T13 | M04 | `lse_remover` | Remoção da cabeça, meio e cauda | Remover somente o elemento correspondente | Teste passou | Aprovado |
| T14 | M04 | `lse_remover_inicio` | Lista vazia e lista com vários elementos | Retornar a carga removida ou NULL e atualizar o tamanho | Teste passou | Aprovado |
| T15 | M04 | `lse_remover_inicio` | Lista com um único elemento | Retornar a carga e deixar a lista vazia | Teste passou | Aprovado |
| T16 | M04 | `lse_remover` | Elementos duplicados | Remover somente a primeira ocorrência | Teste passou | Aprovado |
| T17 | M04 | Carga genérica | Busca e remoção de música por ID | Comparação utilizando callback | Teste passou | Aprovado |
| T18 | M01 | `musica_criar` | Título NULL | Retornar NULL | Teste passou | Aprovado |
| T19 | M01 | `musica_criar` | Artista NULL | Retornar NULL | Teste passou | Aprovado |
| T20 | M01 | `musica_criar` | Título ou artista com 80 caracteres | Retornar NULL sem ultrapassar os vetores | Teste passou | Aprovado |
| T21 | M01 | `musica_destruir` | Destruir carga NULL | Não provocar erro | Teste passou | Aprovado |
| T22 | M05 | `lse_inserir_ordenado` | Lista vazia e inserção no início, meio e fim | Manter a lista ordenada e atualizar o tamanho | Teste passou | Aprovado |
| T23 | M05 | `lse_inserir_ordenado` | Elementos duplicados | Preservar a ordem de chegada | Teste passou | Aprovado |
| T24 | M05 | `lse_inserir_ordenado` | Lista nula e comparador nulo | Retornar 0 sem modificar a lista | Teste passou | Aprovado |
| T25 | M05 | `lse_inserir_ordenado` | Reinserção da mesma carga | Permitir a inserção e atualizar o tamanho | Teste passou | Aprovado |
| T26 | M05 | Carga genérica | Inserção ordenada de músicas por ID | Comparação utilizando callback | Teste passou | Aprovado |
| T27 | M06 | `pilha_criar` | Criar pilha vazia | Retornar pilha válida | Teste passou | Aprovado |
| T28 | M06 | `pilha_empilhar` | Empilhar elementos | Elementos adicionados ao topo | Teste passou | Aprovado |
| T29 | M06 | `pilha_desempilhar` | Desempilhar elementos | Retornar elementos na ordem LIFO | Teste passou | Aprovado |
| T30 | M06 | `pilha_topo` | Consultar topo | Retornar o elemento sem removê-lo | Teste passou | Aprovado |
| T31 | M06 | `pilha_destruir` | Destruir pilha | Liberar estrutura sem erro | Teste passou | Aprovado |
| T32 | M07 | `player_criar` | Criar player | Player sem música atual e com pilhas vazias | Teste passou | Aprovado |
| T33 | M07 | `player_reproduzir` | Reproduzir músicas diferentes | Atualizar música atual e histórico | Teste passou | Aprovado |
| T34 | M07 | `player_anterior` | Navegar para música anterior | Recuperar música do histórico | Teste passou | Aprovado |
| T35 | M07 | `player_avancar` | Avançar na navegação | Recuperar música da pilha de avanço | Teste passou | Aprovado |
| T36 | M07 | `player_reproduzir` | Reproduzir a mesma música | Manter o estado sem alterações | Teste passou | Aprovado |
| T37 | M07 | Navegação independente | Utilizar dois players | Manter históricos independentes | Teste passou | Aprovado |
| T38 | M07 | Argumentos inválidos | Utilizar player ou música NULL | Retornar valores previstos pelo contrato | Teste passou | Aprovado |
| T39 | M08 | `fila_criar` | Criar fila vazia | Retornar fila válida | Teste passou | Aprovado |
| T40 | M08 | `fila_enfileirar` | Inserir elementos na fila | Inserir no final, preservando FIFO | Teste passou | Aprovado |
| T41 | M08 | `fila_desenfileirar` | Remover elementos | Retornar na ordem FIFO | Teste passou | Aprovado |
| T42 | M08 | `fila_frente` | Consultar fila não vazia | Retornar o primeiro elemento sem removê-lo | Teste passou | Aprovado |
| T43 | M08 | `fila_destruir` | Destruir fila com callback | Liberar cargas restantes utilizando callback | Teste passou | Aprovado |
| T44 | M08 | Argumentos inválidos | Utilizar fila NULL | Retornos conforme contrato | Teste passou | Aprovado |
| T45 | M08 | LSE com ponteiro fim | Inserções e remoções em diferentes posições | Verificar o funcionamento da lista após inserções e remoções, incluindo lista vazia e elemento único | Teste passou | Aprovado |
| T46 | M08 | `lse_inserir_fim` | Análise da implementação | Inserção no final com complexidade O(1) | Código utiliza diretamente o ponteiro `fim`, sem percorrer a lista | Verificado |
| T47 | M09 | `player_enfileirar` | Enfileirar músicas | Inserir no final da fila sem alterar a música atual | Teste passou | Aprovado |
| T48 | M09 | `player_proxima` | Consultar a próxima música | Retornar a primeira música da fila sem removê-la | Teste passou | Aprovado |
| T49 | M09 | `player_proximo` | Reproduzir músicas da fila | Reproduzir e remover elementos na ordem FIFO | Teste passou | Aprovado |
| T50 | M09 | Fila vazia | Consultar e reproduzir a próxima música | Retornar NULL e 0, respectivamente | Teste passou | Aprovado |
| T51 | M09 | Referências duplicadas | Enfileirar a mesma música mais de uma vez | Permitir duplicatas sem alterar indevidamente o histórico | Teste passou | Aprovado |
| T52 | M09 | Independência entre fila e pilhas | Navegar entre músicas e realizar reprodução direta | Manter os elementos da fila | Teste passou | Aprovado |
| T53 | M09 | Limpeza do avanço | Reproduzir uma música diferente da atual pela fila | Limpar a pilha de avanço | Teste passou | Aprovado |
| T54 | M09 | Argumentos inválidos | Utilizar player NULL ou música NULL | Retornos conforme contrato | Teste passou | Aprovado |
| T55 | M09 | Players independentes | Utilizar dois players com filas distintas | Manter filas independentes | Teste passou | Aprovado |
| T56 | M09 | `player_destruir` | Destruir player com referências de músicas | Liberar estruturas sem destruir as músicas | Teste passou | Aprovado |
| T57 | M10 | `biblioteca_salvar` | Salvar biblioteca com músicas válidas | Gravar os registros no arquivo, preservando os campos | Testes oficiais passaram | Aprovado |
| T58 | M10 | `biblioteca_carregar` | Carregar arquivo válido | Reconstruir a biblioteca preservando ordem e dados | Testes oficiais passaram | Aprovado |
| T59 | M10 | Persistência | Salvar e carregar biblioteca vazia | Recuperar uma lista vazia válida | Testes oficiais passaram | Aprovado |
| T60 | M10 | `biblioteca_carregar` | Arquivo com registros inválidos | Retornar NULL e liberar a lista parcial | Testes oficiais passaram | Aprovado |
| T61 | M10 | `biblioteca_salvar` | Biblioteca com registro inválido | Não truncar o arquivo existente | Testes oficiais passaram | Aprovado |
| T62 | M10 | Conversão numérica | ID mínimo e duração máxima do tipo int | Converter os valores sem perda | Teste adicional passou | Aprovado |
| T63 | M10 | Limites dos textos | Título e artista com 79 caracteres | Salvar e recuperar os campos corretamente | Teste adicional passou | Aprovado |
| T64 | M10 | Demonstração prática | Salvar em uma execução e carregar em outra | Recuperar as três músicas salvas | Demonstração concluída com sucesso | Aprovado |
| T65 | M11 | `player_criar` | Criar player sem músicas | Retornar player válido, sem música atual e sem próxima música | Teste de integração passou | Aprovado |
| T66 | M11 | `player_reproduzir` | Reproduzir a primeira música | Definir a música atual corretamente | Teste de integração passou | Aprovado |
| T67 | M11 | `player_enfileirar` | Enfileirar duas músicas | Inserir as músicas na fila, preservando a ordem | Teste de integração passou | Aprovado |
| T68 | M11 | `player_proxima` | Consultar a próxima música | Retornar a primeira música da fila sem removê-la | Teste de integração passou | Aprovado |
| T69 | M11 | `player_proximo` | Reproduzir a próxima música da fila | Atualizar a música atual e consumir a primeira entrada da fila | Teste de integração passou | Aprovado |
| T70 | M11 | `player_anterior` | Voltar à música anterior | Recuperar a música armazenada no histórico | Teste de integração passou | Aprovado |
| T71 | M11 | `player_avancar` | Avançar na navegação | Recuperar a música armazenada na pilha de avanço | Teste de integração passou | Aprovado |
| T72 | M11 | Navegação do Player | Alternar entre anterior, próximo e avanço | Manter o estado de navegação conforme as operações realizadas | Teste de integração passou | Aprovado |
| T73 | M11 | Fila de reprodução | Consultar e consumir músicas da fila | Preservar a ordem FIFO e atualizar a fila corretamente | Teste de integração passou | Aprovado |
| T74 | M11 | Player sem músicas | Consultar próxima música, voltar e avançar | Retornar os valores previstos para um player vazio | Teste de integração passou | Aprovado |
| T75 | M11 | Persistência | Salvar biblioteca com três músicas | Gravar os registros no arquivo | Teste de integração passou | Aprovado |
| T76 | M11 | Persistência | Carregar biblioteca salva | Reconstruir a lista com as três músicas | Teste de integração passou | Aprovado |
| T77 | M11 | Integridade dos dados | Comparar músicas antes e depois do carregamento | Preservar IDs, títulos, artistas, durações e ordem | Teste de integração passou | Aprovado |
| T78 | M11 | Player e memória | Destruir player e biblioteca | Liberar as estruturas sem erros de memória | Teste de integração passou | Aprovado |
| T79 | M11 | Sanitizadores | Executar teste com AddressSanitizer e UndefinedBehaviorSanitizer | Verificar erros de memória e comportamento indefinido | Teste executado sem diagnósticos dos sanitizadores | Aprovado |
| T80 | M11 | Persistência e aplicação | Tentar carregar arquivo inválido durante a execução | Rejeitar o arquivo sem substituir a biblioteca que já está na memória | Música de ID 99 permaneceu disponível após a falha de carregamento | Aprovado |

## 2. Casos-limite

- Argumentos nulos na criação de música: verificados na M01.- Textos maiores que a capacidade dos vetores: verificados na M01.
- Destruição de ponteiro nulo: verificada na M01.
- Estrutura vazia: coberta na M02, M03 e M04.
- Estrutura com um elemento: verificada nos testes de remoção da M04.
- Chave inexistente: verificada nos testes de busca e remoção da M04.
- Elementos duplicados: verificados na M04, removendo somente a primeira ocorrência.
- Argumentos inválidos: verificados na M04, incluindo lista nula e comparador nulo.
- Carga genérica: verificada na M03 e M04 com inteiros, strings e estrutura de música.
- Falha de alocação: não simulada. As funções possuem verificações para tratar retorno NULL de malloc.
- Inserção ordenada: verificada na M05 em lista vazia, início, meio e fim.
- Estabilidade de elementos duplicados: verificada na M05.
- Reinserção da mesma carga: verificada na M05.
- Argumentos inválidos na inserção ordenada: verificados na M05, incluindo lista nula e comparador nulo.
- Pilha vazia: verificada na M06 (`pilha_topo` e `pilha_desempilhar` retornam NULL).
- Reuso após esvaziar: verificado na M06.
- Intercalação de empilhar, consultar e desempilhar: verificada na M06 pelo teste próprio `intercalacao`.
- Pilhas independentes: verificado o funcionamento de duas pilhas distintas.
- Propriedade das cargas na Pilha: a carga desempilhada volta ao chamador sem ser liberada; na destruição, o callback libera somente as cargas restantes.
- Argumentos inválidos na Pilha: verificados com pilha NULL.
- Falha de alocação em `pilha_criar`: tratada (libera a pilha se a lista falhar), mas não simulada.
- Fila de reprodução vazia: verificada na M09.
- Argumentos inválidos no Player: verificados na M09, incluindo player NULL e música NULL.
- Referências duplicadas na fila de reprodução: verificadas na M09.
- Primeira reprodução pela fila: verificada na M09, sem empilhar NULL no histórico.
- Consulta sem remoção: verificada na M09.
- Independência entre fila e pilhas: verificada na M09.
- Limpeza da pilha de avanço: verificada na M09.
- Players com filas independentes: verificados na M09.
- Propriedade das músicas: verificado na M09 que as músicas permanecem válidas após a destruição do Player.
- Falha de alocação no Player: tratada na implementação, mas não simulada.
- Fila vazia: verificada na M08, incluindo consulta à frente e desenfileiramento.
- Ordem FIFO: verificada na M08 com inserções e remoções consecutivas.
- Filas independentes: verificado o funcionamento de duas filas distintas.
- Propriedade das cargas na Fila: a carga removida é retornada ao chamador e não é liberada pela Fila; as cargas restantes podem ser liberadas pelo callback de destruição.
- Callback de destruição: verificada a liberação das cargas restantes ao destruir a Fila.
- Argumentos inválidos na Fila: verificados com fila NULL.
- Ponteiro fim da LSE: verificada sua atualização em inserções e remoções, incluindo lista vazia e elemento único.
- Otimização: a inserção no final utiliza diretamente o ponteiro `fim`, sem percorrer a lista.
- Biblioteca vazia: verificada na M10.
- Arquivo inexistente: verificado na M10.
- Argumentos nulos ou caminho vazio: verificados na M10.
- Registros com campos ausentes ou extras: verificados na M10.
- Campos textuais vazios ou maiores que o limite permitido: verificados na M10.
- Caracteres inválidos nos campos: verificados na M10.
- Números fora do intervalo de `int` ou com formato inválido: verificados na M10.
- Linhas longas e caracteres NUL: verificados na M10.
- Arquivos com final de linha LF ou CRLF: verificados na M10.
- Último registro sem quebra de linha: verificado na M10.
- Falha durante o carregamento: verificada a liberação da lista parcial na M10.
- Registro inválido no salvamento: verificado que o arquivo existente não é truncado na M10.
- Player recém-criado: verificado na M11, sem música atual e sem próxima música.
- Fila de reprodução com duas músicas: verificada na M11, preservando a ordem de reprodução.
- Consulta da próxima música sem remoção: verificada na M11.
- Navegação entre histórico e avanço: verificada na M11 por meio da alternância entre `player_anterior`, `player_avancar` e `player_proximo`.
- Tentativa de avançar sem músicas disponíveis na pilha de avanço: verificada na M11, retornando 0.
- Tentativa de reproduzir a próxima música com a fila vazia: verificada na M11, retornando 0.
- Consulta da próxima música com a fila vazia: verificada na M11, retornando NULL.
- Persistência de biblioteca com três músicas: verificada na M11.
- Preservação da ordem e dos campos das músicas após carregar a biblioteca: verificada na M11.
- Carregamento de arquivo inválido durante a execução: verificado na aplicação, mantendo a biblioteca que já estava na memória.
- Integridade de memória: verificada na M11 com AddressSanitizer e UndefinedBehaviorSanitizer, sem diagnósticos.

## 3. Gerenciamento de memória

## Memória

Nas missões M01 a M11, foram realizados testes relacionados à criação, destruição, inserção, remoção, navegação, persistência, integração dos módulos e tratamento de argumentos inválidos.

A responsabilidade pela liberação das cargas foi mantida conforme os contratos de cada TAD. Na M06 e na M07, as estruturas Pilha e Player liberam seus próprios nós e estruturas, sem destruir as músicas armazenadas. Na M08, a Fila permite que a carga removida seja retornada ao chamador, sem liberá-la automaticamente. As cargas restantes podem ser liberadas pelo callback de destruição.

Na M09, o Player passou a liberar também a fila de reprodução, sem destruir as músicas armazenadas. A remoção da próxima música ocorre somente após o sucesso da reprodução, preservando a fila em caso de falha de alocação.

Na M10, o módulo de persistência cria novas músicas durante o carregamento do arquivo. Quando ocorre algum erro, a lista parcialmente construída é destruída e as músicas já alocadas são liberadas. Após um carregamento bem-sucedido, a lista retornada pertence ao chamador, que deve liberá-la utilizando `musica_destruir`.

Na M11, foi verificada a integração entre Player, Pilha, Fila, LSE, Música e Persistência. O Player libera suas próprias estruturas e nós, sem destruir as músicas, que continuam pertencendo à biblioteca. O teste também verifica a destruição das estruturas após o uso e a reconstrução da biblioteca a partir do arquivo salvo. A execução com AddressSanitizer e UndefinedBehaviorSanitizer foi concluída sem apresentar diagnósticos.

## 4. Comandos executados

```bash
make -f missoes/M02/Makefile.incremental test_m02
make -f missoes/M03/Makefile.incremental test_m03
make -f missoes/M04/Makefile.incremental test_m04
make -f missoes/M05/Makefile.incremental test_m05
make -f missoes/M06/Makefile.incremental test_m06
make -f missoes/M07/Makefile.incremental test_m07
make -f missoes/M08/Makefile.incremental test_m08
make -f missoes/M09/Makefile.incremental test_m09
make test
make test_missoes
make test_m10
make test_missoes
make test_m11_san
```

### M02

- Comando executado: `make -f missoes/M02/Makefile.incremental test_m02`
- Resultado obtido: `M02: teste de contrato passou.`
- Status: APROVADO.

### M03

- Comando executado: `make -f missoes/M03/Makefile.incremental test_m03`
- Resultado obtido: `M03: todos os testes passaram.`
- Status: APROVADO.

### M04

- Comando executado: `make -f missoes/M04/Makefile.incremental test_m04`
- Resultado obtido: `M04: todos os testes passaram.`
- Status: APROVADO.

### M05

- Comando executado: `make -f missoes/M05/Makefile.incremental test_m05`
- Resultado obtido: `M05: todos os testes passaram.`
- Status: APROVADO.

### M06

- Comando executado: `make -f missoes/M06/Makefile.incremental test_m06`
- Resultado obtido: `M06: todos os testes passaram.`
- Status: APROVADO.

### M07

- Comando executado: `make -f missoes/M07/Makefile.incremental test_m07`
- Resultado obtido: `M07: todos os testes passaram.`
- Status: APROVADO.

### M08

- Comando executado: `make -f missoes/M08/Makefile.incremental test_m08`
- Resultado obtido: `M08: testes aprovados`.
- Status: APROVADO.

### M09

- Comando executado: `make test_missoes`
- Resultado obtido: `M09: testes aprovados.`
- Status: APROVADO.

### M10

- Comando executado: `make test_m10`
- Resultado obtido: `M10: testes passaram`.
- Teste adicional: `tests/test_persistencia_extra.c`.
- Resultado do teste adicional: `Teste adicional M10: passou.`
- Demonstração prática: `tests/demo_salvar.c` salvou três músicas em `data/biblioteca.txt`; em uma execução separada, `tests/demo_carregar.c` recuperou as três músicas, mantendo a ordem e os campos.
- Status: APROVADO.

### M11

- Comando executado: `make test_missoes`
- Resultado obtido: `M11: integracao aprovada`.
- Status: APROVADO.

**Teste com sanitizadores:**

- Comando executado: `make test_m11_san`
- Sanitizadores utilizados: AddressSanitizer e UndefinedBehaviorSanitizer.
- Resultado obtido: `M11: integracao aprovada`.
- Resultado adicional: nenhum diagnóstico dos sanitizadores foi apresentado.
- Status: APROVADO.

**Teste manual de carregamento inválido:**

- Foi inserida uma música de ID 99 na biblioteca durante a execução.
- Foi realizada uma tentativa de carregar um arquivo inválido.
- A aplicação apresentou a mensagem `Erro ao carregar biblioteca.`
- A música de ID 99 continuou disponível ao listar a biblioteca.
- Resultado: a biblioteca existente na memória foi preservada.
- Status: APROVADO.

## 5. Testes de regressão

- As missões M02, M03, M04, M05, M06, M07 e M08 foram executadas individualmente e passaram.
- Os testes gerais executados pelo comando `make test` passaram, com os resultados `test_musica: OK`, `test_lse: OK`, `test_pilha: OK` e `test_fila: OK`.
- O comando `make test_missoes` confirmou a aprovação das missões M02 a M11.
- A execução da M10 foi realizada separadamente pelo comando `make test_m10`, com resultado aprovado.
- A M11 também foi executada com AddressSanitizer e UndefinedBehaviorSanitizer por meio do comando `make test_m11_san`, sem diagnósticos dos sanitizadores.
- O teste manual de carregamento de arquivo inválido confirmou que a biblioteca existente na memória permanece preservada após uma tentativa de carregamento malsucedida.

## 6. Conclusão geral

As missões M01 a M11 foram verificadas por meio de testes incrementais, contemplando as estruturas de dados, suas operações, a navegação entre músicas no Player, a persistência da biblioteca e a integração dos módulos.

Os testes confirmaram o funcionamento da criação e destruição de músicas, da Lista Simplesmente Encadeada (LSE), da Pilha, da Fila e da navegação entre músicas no Player. Também foi validada a otimização da LSE, com a utilização do ponteiro `fim` para realizar inserções no final em complexidade O(1).

Na M09, foi validada a integração da fila de reprodução ao Player, preservando a ordem FIFO, a independência entre a fila e as pilhas e a propriedade das músicas.

Na M10, foi implementado o módulo de persistência, permitindo salvar a biblioteca em um arquivo textual e recuperá-la em uma execução posterior, preservando a ordem e os dados das músicas. Os testes oficiais, o teste adicional e a demonstração prática foram concluídos com sucesso.

Na M11, foi realizado um teste de integração envolvendo os módulos de música, LSE, Player e persistência. Foram verificadas as operações de reprodução, fila, histórico, avanço, navegação e salvamento e carregamento da biblioteca. Também foi realizado um teste manual para confirmar que uma tentativa de carregar um arquivo inválido não substitui a biblioteca já existente na memória.

As missões M02 a M11 foram aprovadas na execução do comando `make test_missoes`. A M11 também foi aprovada na execução com AddressSanitizer e UndefinedBehaviorSanitizer, sem diagnósticos apresentados.

Dessa forma, os testes realizados confirmaram o funcionamento integrado dos módulos e a preservação das funcionalidades implementadas nas missões anteriores.
