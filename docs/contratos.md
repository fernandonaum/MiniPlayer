# Contratos dos TADs
Para **cada função**, preencher:
- Nome e assinatura:
- Pré-condições:
- Pós-condições:
- Valor de retorno em sucesso/falha:
- Quem aloca/libera a memória:
- Invariantes preservadas:
- Testes associados:

## Invariantes da LSE
- `tamanho >= 0`.
- `tamanho == 0` se e somente se `inicio == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.

## M02

### lse_criar
- Nome e assinatura: `t_lse *lse_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: existe uma lista vazia (`inicio == NULL`, `tamanho == 0`).
- Valor de retorno em sucesso/falha: ponteiro para a lista; `NULL` se o `malloc` falhar.
- Quem aloca/libera a memória: a função aloca; quem chamou libera com `lse_destruir`.
- Invariantes preservadas: `tamanho == 0` se e somente se `inicio == NULL`.
- Testes associados: `missoes/M02/TESTE_INCREMENTAL_M02.c` (`teste_lista_vazia`).

### lse_tamanho
- Nome e assinatura: `int lse_tamanho(const t_lse *lista)`
- Pré-condições: lista criada por `lse_criar` (ou `NULL`).
- Pós-condições: a lista não é alterada.
- Valor de retorno em sucesso/falha: número de elementos; 0 para lista recém-criada. [Decisão: 0 também para lista `NULL`.]
- Quem aloca/libera a memória: ninguém.
- Invariantes preservadas: todas (só leitura).
- Testes associados: `TESTE_INCREMENTAL_M02.c` (`lse_tamanho(l) == 0`).

### lse_primeiro
- Nome e assinatura: `void *lse_primeiro(const t_lse *lista)`
- Pré-condições: lista criada por `lse_criar` (ou `NULL`).
- Pós-condições: a lista não é alterada; o elemento não é removido.
- Valor de retorno em sucesso/falha: carga do primeiro nó; `NULL` se a lista estiver vazia.
- Quem aloca/libera a memória: ninguém; a carga continua pertencendo a quem a criou.
- Invariantes preservadas: todas (só leitura).
- Testes associados: `TESTE_INCREMENTAL_M02.c` (`lse_primeiro(l) == NULL`).

### lse_destruir
- Nome e assinatura: `void lse_destruir(t_lse *lista, void (*destruir_carga)(void *))`
- Pré-condições: lista criada por `lse_criar`; não pode ser usada depois da chamada.
- Pós-condições: a memória da lista e dos nós é liberada; as cargas só são liberadas se `destruir_carga != NULL`.
- Valor de retorno em sucesso/falha: não retorna valor.
- Quem aloca/libera a memória: a função libera a lista e os nós; as cargas são de quem as criou.
- Invariantes preservadas: não se aplica (a lista deixa de existir).
- Testes associados: `TESTE_INCREMENTAL_M02.c` (chamada final do teste).

## M03

### lse_inserir_inicio
- Nome e assinatura: `int lse_inserir_inicio(t_lse *lista, void *carga)`
- Pré-condições: lista válida; carga pode ser NULL.
- Pós-condições: novo nó inserido no início; tamanho incrementado em 1.
- Valor de retorno em sucesso/falha: 1 em sucesso; 0 se lista for NULL ou ocorrer falha de alocação.
- Quem aloca/libera a memória: a função aloca o nó; a carga continua pertencendo a quem a criou.
- Invariantes preservadas: tamanho corresponde à quantidade de nós; último nó aponta para NULL.
- Testes associados: `missoes/M03/test_m03.c` (`teste_encadeamento_e_percurso`).

### lse_percorrer
- Nome e assinatura: `void lse_percorrer(const t_lse *lista, t_lse_visitar cb_visitar)`
- Pré-condições: nenhuma; a função aceita lista ou callback NULL.
- Pós-condições: visita os elementos na ordem da lista. Se a lista ou o callback forem NULL, não realiza nenhuma operação.
- Valor de retorno em sucesso/falha: não retorna valor; não faz nada se lista ou callback forem NULL.
- Quem aloca/libera a memória: ninguém.
- Invariantes preservadas: todas, pois não modifica a lista.
- Testes associados: `missoes/M03/test_m03.c` (`teste_lista_vazia` e `teste_encadeamento_e_percurso`).

### lse_destruir
- Nome e assinatura: `void lse_destruir(t_lse *lista, void (*destruir_carga)(void *))`
- Pré-condições: lista válida ou NULL; não utilizar a lista após a chamada.
- Pós-condições: nós e lista liberados; callback chamado para cada carga quando fornecido.
- Valor de retorno em sucesso/falha: não retorna valor.
- Quem aloca/libera a memória: libera os nós e a lista; o callback pode liberar as cargas.
- Invariantes preservadas: não se aplica após a destruição.
- Testes associados: `missoes/M03/test_m03.c` (`teste_destruicao_com_callback`).

## M04

### lse_inserir_fim
- Nome e assinatura: `int lse_inserir_fim(t_lse *lista, void *carga)`
- Pré-condições: lista válida; carga pode ser NULL.
- Pós-condições: novo nó inserido no final; tamanho incrementado em 1.
- Valor de retorno em sucesso/falha: 1 em sucesso; 0 se lista for NULL ou ocorrer falha de alocação.
- Quem aloca/libera a memória: a função aloca o nó; a carga continua pertencendo a quem a criou.
- Invariantes preservadas: tamanho corresponde à quantidade de nós; último nó aponta para NULL.
- Testes associados: `missoes/M04/test_m04.c` (`teste_inserir_fim_e_buscar`).

### lse_buscar
- Nome e assinatura: `void *lse_buscar(const t_lse *lista, const void *chave, t_comparador comparar)`
- Pré-condições: lista válida e comparador válido; se algum deles for NULL, a função retorna NULL.
- Pós-condições: lista permanece inalterada.
- Valor de retorno em sucesso/falha: carga da primeira correspondência; NULL se não encontrar ou se lista/comparador forem NULL.
- Quem aloca/libera a memória: ninguém.
- Invariantes preservadas: todas, pois só realiza leitura.
- Testes associados: `missoes/M04/test_m04.c` (`teste_inserir_fim_e_buscar` e `teste_generico_musicas`).

### lse_remover
- Nome e assinatura: `void *lse_remover(t_lse *lista, const void *chave, t_comparador comparar)`
- Pré-condições: lista válida e comparador válido; se algum deles for NULL, a função retorna NULL.
- Pós-condições: primeira ocorrência removida; nós reencadeados; tamanho decrementado em 1.
- Valor de retorno em sucesso/falha: carga removida; NULL se não encontrar ou se os argumentos forem inválidos.
- Quem aloca/libera a memória: libera somente o nó; a carga continua pertencendo a quem a criou.
- Invariantes preservadas: tamanho corresponde à quantidade de nós; encadeamento permanece válido.
- Testes associados: `missoes/M04/test_m04.c` (`teste_remover_cabeca_meio_cauda` e `teste_generico_musicas`).

### lse_remover_inicio
- Nome e assinatura: `void *lse_remover_inicio(t_lse *lista)`
- Pré-condições: lista válida ou NULL.
- Pós-condições: primeiro nó removido; tamanho decrementado em 1.
- Valor de retorno em sucesso/falha: carga removida; NULL se lista estiver vazia ou for NULL.
- Quem aloca/libera a memória: libera somente o nó; a carga continua pertencendo a quem a criou.
- Invariantes preservadas: tamanho corresponde à quantidade de nós; encadeamento permanece válido.
- Testes associados: `missoes/M04/test_m04.c` (`teste_remover_inicio`).

## M05

### lse_inserir_ordenado
- Nome e assinatura: `int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar)`
- Pré-condições: lista válida e comparador válido; a lista deve estar previamente ordenada pelo mesmo critério de comparação.
- Pós-condições: novo nó inserido na posição correta; lista permanece ordenada; elementos iguais preservam a ordem de chegada; tamanho incrementado em 1.
- Valor de retorno em sucesso/falha: 1 em sucesso; 0 se lista ou comparador forem NULL ou ocorrer falha de alocação.
- Quem aloca/libera a memória: a função aloca o nó; a carga continua pertencendo a quem a criou.
- Invariantes preservadas: tamanho corresponde à quantidade de nós; encadeamento permanece válido; último nó aponta para NULL.
- Testes associados: `missoes/M05/test_m05.c` (`teste_vazia_inicio_meio_fim`, `teste_duplicados_estaveis` e `teste_invalido_e_reinsercao`).

## M06

### pilha_criar
- Nome e assinatura: `t_pilha *pilha_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: existe uma pilha vazia com uma lista interna vazia e `altura == 0`.
- Valor de retorno em sucesso/falha: ponteiro para a pilha; `NULL` se alguma alocação falhar, liberando qualquer alocação parcial.
- Quem aloca/libera a memória: a função aloca a pilha e a lista; quem chamou libera com `pilha_destruir`.
- Invariantes preservadas: `altura` é igual ao número de elementos da lista; pilha nova está vazia.
- Testes associados: `missoes/M06/test_m06.c` (`lifo`, `independentes`, `propriedade`, `intercalacao`).

### pilha_empilhar
- Nome e assinatura: `int pilha_empilhar(t_pilha *pilha, void *carga)`
- Pré-condições: pilha válida; carga não nula.
- Pós-condições: a carga passa a ser o topo; `altura` incrementada em 1.
- Valor de retorno em sucesso/falha: 1 em sucesso; 0 se a pilha for `NULL` ou ocorrer falha de alocação, sem alterar a pilha.
- Quem aloca/libera a memória: a lista aloca o nó; a carga continua pertencendo a quem a criou.
- Invariantes preservadas: `altura` só aumenta quando a lista confirma a inserção.
- Testes associados: `test_m06.c` (`lifo`, `independentes`, `invalidos`, `intercalacao`).

### pilha_desempilhar
- Nome e assinatura: `void *pilha_desempilhar(t_pilha *pilha)`
- Pré-condições: pilha válida ou `NULL`.
- Pós-condições: o topo é removido; `altura` decrementada em 1.
- Valor de retorno em sucesso/falha: carga do topo; `NULL` se a pilha estiver vazia ou for inválida.
- Quem aloca/libera a memória: libera somente o nó; a carga não é liberada e volta ao chamador.
- Invariantes preservadas: ordem LIFO; `altura` igual ao número de elementos.
- Testes associados: `test_m06.c` (`lifo`, `independentes`, `propriedade`, `invalidos`, `intercalacao`).

### pilha_topo
- Nome e assinatura: `void *pilha_topo(const t_pilha *pilha)`
- Pré-condições: pilha válida ou `NULL`.
- Pós-condições: a pilha não é alterada; o elemento não é removido.
- Valor de retorno em sucesso/falha: carga do topo; `NULL` se a pilha estiver vazia ou for inválida.
- Quem aloca/libera a memória: ninguém.
- Invariantes preservadas: todas (somente leitura).
- Testes associados: `test_m06.c` (`lifo`, `independentes`, `invalidos`, `intercalacao`).

### pilha_destruir
- Nome e assinatura: `void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *))`
- Pré-condições: pilha válida ou `NULL`; a pilha não pode ser usada depois da chamada.
- Pós-condições: nós, lista e objeto pilha liberados; o callback, se fornecido, é chamado para cada carga restante.
- Valor de retorno em sucesso/falha: não retorna valor; `NULL` não tem efeito.
- Quem aloca/libera a memória: libera nós, lista e pilha; as cargas só são liberadas se houver callback (pilha com referências emprestadas usa callback `NULL`).
- Invariantes preservadas: não se aplica após a destruição.
- Testes associados: `test_m06.c` (`propriedade`, `invalidos`, `intercalacao`).

## M07

### player_criar
- Nome e assinatura: `t_player *player_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: cria um player sem música atual e com duas pilhas vazias.
- Valor de retorno em sucesso/falha: ponteiro para o player; NULL em falha de alocação.
- Quem aloca/libera a memória: aloca o controlador e as duas pilhas.
- Invariantes preservadas: histórico e avanço independentes; música atual inicialmente NULL.
- Testes associados: `missoes/M07/test_m07.c`.

### player_reproduzir
- Nome e assinatura: `int player_reproduzir(t_player *p, t_musica *m)`
- Pré-condições: player e música diferentes de NULL.
- Pós-condições: se a música for diferente da atual, guarda a atual no histórico, seleciona a nova e limpa o avanço. Se for a mesma referência, não altera o estado.
- Valor de retorno em sucesso/falha: 1 em sucesso; 0 para argumentos inválidos ou falha ao empilhar.
- Quem aloca/libera a memória: a pilha aloca os nós; as músicas continuam pertencendo ao chamador.
- Invariantes preservadas: não armazena NULL nas pilhas; falha de empilhamento preserva o estado.
- Testes associados: `missoes/M07/test_m07.c` (`navegacao` e `invalidos`).

### player_anterior
- Nome e assinatura: `int player_anterior(t_player *p)`
- Pré-condições: player válido.
- Pós-condições: transfere a música atual para o avanço e recupera a música do topo do histórico.
- Valor de retorno em sucesso/falha: 1 em sucesso; 0 se o histórico estiver vazio, player inválido ou empilhamento falhar.
- Quem aloca/libera a memória: a pilha aloca os nós; as músicas não são liberadas.
- Invariantes preservadas: falha de empilhamento não altera o estado anterior.
- Testes associados: `missoes/M07/test_m07.c` (`navegacao`).

### player_avancar
- Nome e assinatura: `int player_avancar(t_player *p)`
- Pré-condições: player válido.
- Pós-condições: transfere a música atual para o histórico e recupera a música do topo do avanço.
- Valor de retorno em sucesso/falha: 1 em sucesso; 0 se o avanço estiver vazio, player inválido ou empilhamento falhar.
- Quem aloca/libera a memória: a pilha aloca os nós; as músicas não são liberadas.
- Invariantes preservadas: falha de empilhamento não altera o estado anterior.
- Testes associados: `missoes/M07/test_m07.c` (`navegacao`).

### player_atual
- Nome e assinatura: `t_musica *player_atual(const t_player *p)`
- Pré-condições: player válido ou NULL.
- Pós-condições: retorna a referência da música atual sem alterar o player.
- Valor de retorno em sucesso/falha: referência da música atual; NULL se não houver música ou player.
- Quem aloca/libera a memória: ninguém.
- Invariantes preservadas: todas.
- Testes associados: `missoes/M07/test_m07.c` (`navegacao` e `invalidos`).

### player_destruir
- Nome e assinatura: `void player_destruir(t_player *p)`
- Pré-condições: player válido ou NULL.
- Pós-condições: libera as duas pilhas e o controlador, sem destruir as músicas.
- Valor de retorno em sucesso/falha: não retorna valor.
- Quem aloca/libera a memória: libera o controlador, as pilhas e seus nós; as músicas permanecem com o proprietário.
- Invariantes preservadas: não se aplica após a destruição.
- Testes associados: `missoes/M07/test_m07.c` (`navegacao`, `independentes` e `invalidos`).

## M08

### fila_criar
- Nome e assinatura: `t_fila *fila_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: cria uma fila vazia com uma LSE interna.
- Valor de retorno em sucesso/falha: ponteiro para a fila; NULL em falha de alocação.
- Quem aloca/libera a memória: aloca a fila e a lista interna.
- Invariantes preservadas: fila inicialmente vazia.
- Testes associados: `missoes/M08/test_m08.c` (`fifo`).

### fila_enfileirar
- Nome e assinatura: `int fila_enfileirar(t_fila *fila, void *carga)`
- Pré-condições: fila válida.
- Pós-condições: adiciona a carga ao final da fila.
- Valor de retorno em sucesso/falha: 1 em sucesso; 0 em caso de fila inválida ou falha de alocação.
- Quem aloca/libera a memória: a LSE aloca o nó; a carga continua pertencendo a quem a criou.
- Invariantes preservadas: mantém a ordem FIFO.
- Testes associados: `missoes/M08/test_m08.c` (`fifo` e `propriedade`).

### fila_desenfileirar
- Nome e assinatura: `void *fila_desenfileirar(t_fila *fila)`
- Pré-condições: fila válida ou NULL.
- Pós-condições: remove o primeiro elemento da fila.
- Valor de retorno em sucesso/falha: carga removida; NULL se a fila estiver vazia ou for inválida.
- Quem aloca/libera a memória: libera somente o nó; a carga continua pertencendo a quem a criou.
- Invariantes preservadas: mantém a ordem FIFO.
- Testes associados: `missoes/M08/test_m08.c` (`fifo` e `propriedade`).

### fila_frente
- Nome e assinatura: `void *fila_frente(const t_fila *fila)`
- Pré-condições: fila válida ou NULL.
- Pós-condições: consulta o primeiro elemento sem removê-lo.
- Valor de retorno em sucesso/falha: carga da frente; NULL se a fila estiver vazia ou for inválida.
- Quem aloca/libera a memória: ninguém.
- Invariantes preservadas: não modifica a fila.
- Testes associados: `missoes/M08/test_m08.c` (`fifo`).

### fila_destruir
- Nome e assinatura: `void fila_destruir(t_fila *fila, void (*destruir_carga)(void *))`
- Pré-condições: fila válida ou NULL.
- Pós-condições: libera a fila e sua lista interna; as cargas restantes são liberadas quando um callback é fornecido.
- Valor de retorno em sucesso/falha: não retorna valor.
- Quem aloca/libera a memória: libera a fila e os nós; o callback pode liberar as cargas.
- Invariantes preservadas: não se aplica após a destruição.
- Testes associados: `missoes/M08/test_m08.c` (`fifo` e `propriedade`).

### Otimização da LSE — ponteiro fim
- Representação: `t_lse` possui os ponteiros `inicio` e `fim`, além de `tamanho`.
- Lista vazia: `inicio == NULL`, `fim == NULL` e `tamanho == 0`.
- Lista com um elemento: `inicio == fim`.
- Lista não vazia: `fim` é alcançável a partir de `inicio` e `fim->prox == NULL`.
- Inserção no final: `lse_inserir_fim` utiliza diretamente o ponteiro `fim`, sem percorrer os nós.
- Remoções: `lse_remover_inicio` e `lse_remover` atualizam `fim` quando o último elemento é removido.
- Inserção ordenada: atualiza `fim` quando o novo elemento é inserido no final.
- Complexidade: `lse_inserir_fim` passou de O(n) para O(1), e `fila_enfileirar` também passou de O(n) para O(1).
- Testes associados: `missoes/M08/test_m08.c` (`lista_mista`).

## M09

### player_criar (atualização)
- Nome e assinatura: `t_player *player_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: cria um player com música atual igual a NULL, duas pilhas vazias e uma fila de reprodução vazia.
- Valor de retorno em sucesso/falha: ponteiro para o player; NULL em falha de alocação.
- Quem aloca/libera a memória: aloca o controlador, as duas pilhas e a fila. Em caso de falha, libera todos os recursos já alocados.
- Invariantes preservadas: player inicialmente vazio, com estruturas independentes.
- Testes associados: `missoes/M09/test_m09.c` (`integracao` e `limites`).

### player_enfileirar
- Nome e assinatura: `int player_enfileirar(t_player *p, t_musica *m)`
- Pré-condições: player válido e música diferente de NULL.
- Pós-condições: adiciona uma referência de música ao final da fila de reprodução, permitindo duplicatas.
- Valor de retorno em sucesso/falha: 1 em sucesso; 0 se o player ou a música forem inválidos ou ocorrer falha de alocação.
- Quem aloca/libera a memória: a LSE interna da fila aloca o nó; a música continua pertencendo à biblioteca.
- Invariantes preservadas: mantém a ordem FIFO, não armazena NULL e não modifica a música atual nem as pilhas.
- Testes associados: `missoes/M09/test_m09.c` (`integracao` e `limites`).

### player_proxima
- Nome e assinatura: `t_musica *player_proxima(const t_player *p)`
- Pré-condições: player válido ou NULL.
- Pós-condições: consulta a referência da primeira música da fila sem removê-la.
- Valor de retorno em sucesso/falha: referência da próxima música; NULL se a fila estiver vazia ou o player for inválido.
- Quem aloca/libera a memória: ninguém.
- Invariantes preservadas: não modifica a fila, a música atual ou as pilhas.
- Testes associados: `missoes/M09/test_m09.c` (`integracao` e `limites`).

### player_proximo
- Nome e assinatura: `int player_proximo(t_player *p)`
- Pré-condições: player válido e fila de reprodução não vazia para realizar a operação.
- Pós-condições: reproduz a primeira música da fila e remove exatamente uma entrada após o sucesso da reprodução. Caso a música seja diferente da atual, atualiza o histórico e limpa o avanço. Caso seja a mesma, apenas consome uma entrada da fila.
- Valor de retorno em sucesso/falha: 1 em sucesso; 0 se o player for inválido, a fila estiver vazia ou a reprodução falhar.
- Quem aloca/libera a memória: a pilha pode alocar um nó para o histórico; os nós do avanço são liberados quando necessário e o primeiro nó da fila é liberado após o sucesso. As músicas não são liberadas.
- Invariantes preservadas: mantém a ordem FIFO, não empilha NULL e preserva a fila e o estado anterior em caso de falha de reprodução.
- Testes associados: `missoes/M09/test_m09.c` (`integracao` e `limites`).

### player_destruir (atualização)
- Nome e assinatura: `void player_destruir(t_player *p)`
- Pré-condições: player válido ou NULL.
- Pós-condições: libera as duas pilhas, a fila de reprodução e o controlador, sem destruir as músicas.
- Valor de retorno em sucesso/falha: não retorna valor.
- Quem aloca/libera a memória: libera o controlador e todas as suas estruturas internas; as músicas permanecem com o proprietário.
- Invariantes preservadas: não se aplica após a destruição.
- Testes associados: `missoes/M09/test_m09.c` (`integracao` e `limites`).

### Independência entre fila e pilhas
- `player_reproduzir`: mantém o contrato da M07 e não consome elementos da fila de reprodução.
- `player_anterior`: navega pelo histórico sem modificar a fila.
- `player_avancar`: navega pela pilha de avanço sem modificar a fila.
- Propriedade das músicas: a biblioteca permanece proprietária das músicas, enquanto o player armazena apenas referências emprestadas.
- Testes associados: `missoes/M09/test_m09.c` (`integracao` e `limites`).
 
## M10 — Persistência da biblioteca

### biblioteca_salvar

- Nome e assinatura: `int biblioteca_salvar(const t_lse *biblioteca, const char *caminho)`
- Pré-condições: biblioteca e caminho diferentes de NULL; caminho não vazio; músicas com referências válidas e campos textuais válidos.
- Pós-condições: grava todas as músicas no arquivo, preservando a ordem e as duplicatas. A biblioteca original não é modificada.
- Valor de retorno em sucesso/falha: 1 se todas as escritas e o fechamento forem bem-sucedidos; 0 em caso de argumentos inválidos, registros inválidos, falha de abertura, escrita ou fechamento.
- Quem aloca/libera a memória: não aloca nem libera músicas ou nós. O arquivo é aberto e fechado pela própria função.
- Invariantes preservadas: a lista original e suas cargas permanecem inalteradas.
- Testes associados: `missoes/M10/test_m10.c` e `tests/test_persistencia_extra.c`.

### biblioteca_carregar

- Nome e assinatura: `t_lse *biblioteca_carregar(const char *caminho)`
- Pré-condições: caminho diferente de NULL e não vazio; arquivo em formato textual M10.
- Pós-condições: reconstrói uma nova LSE com as músicas do arquivo, preservando ordem e duplicatas. Aceita arquivo vazio, LF, CRLF e última linha sem quebra.
- Valor de retorno em sucesso/falha: ponteiro para a nova biblioteca em sucesso; NULL em caso de arquivo inexistente, registro inválido, erro de leitura, fechamento ou alocação.
- Quem aloca/libera a memória: a função cria a lista e as músicas. A lista retornada é proprietária das músicas e deve ser destruída com `lse_destruir(lista, musica_destruir)`.
- Invariantes preservadas: a lista reconstruída mantém o tamanho, o encadeamento e a ordem dos registros.
- Testes associados: `missoes/M10/test_m10.c` e `tests/test_persistencia_extra.c`.

### Formato textual M10

- Estrutura: `ID;título;artista;duração`.
- Separador: ponto e vírgula (`;`).
- Campos textuais: de 1 a 79 bytes, sem delimitadores, CR, LF ou NUL.
- Campos numéricos: inteiros decimais dentro do intervalo de `int`; duração não negativa.
- Arquivo vazio: representa uma biblioteca vazia.
- Validação: rejeitar campos ausentes, extras, vazios, números inválidos, linhas longas e NUL embutido.

### Propriedade e gerenciamento de memória

- A biblioteca carregada é proprietária das músicas reconstruídas.
- Se uma inserção falhar, a música ainda não inserida deve ser destruída.
- Se ocorrer qualquer erro durante o carregamento, o arquivo deve ser fechado e a lista parcial destruída com `lse_destruir(biblioteca, musica_destruir)`.
- A biblioteca original não é modificada durante o salvamento. O carregamento cria uma nova biblioteca independente.
- A fila, o histórico e a música atual não fazem parte da persistência M10.

## M11 — Testes de integração

### Integração entre Player e Biblioteca

- Cenário: criar uma biblioteca com músicas, utilizar o Player e executar operações de navegação e reprodução pela fila.
- Pós-condições: as operações devem preservar as referências às músicas e manter o comportamento esperado das estruturas.
- Gerenciamento de memória: o Player deve ser destruído antes da biblioteca, pois mantém referências às músicas pertencentes a ela.
- Persistência: salvar e carregar a biblioteca deve reconstruir os registros preservando seus dados e sua ordem.
- Testes associados: `missoes/M11/test_m11.c`.

### Seleção de músicas por ID e ocorrência

- Identificação: músicas podem possuir IDs iguais, pois a M10 não exige unicidade.
- Entrada: o usuário informa o ID e o número da ocorrência desejada.
- Ocorrência: começa em 1 e segue a ordem das músicas na biblioteca que possuem o ID informado.
- Pós-condições: retorna a referência da música correspondente sem modificar a biblioteca.
- Valor de retorno: ponteiro para a música encontrada ou NULL quando a ocorrência não existir ou a entrada for inválida.
- Gerenciamento de memória: não aloca nem libera músicas; retorna uma referência pertencente à biblioteca.
- Operações associadas: busca, reprodução e enfileiramento.
