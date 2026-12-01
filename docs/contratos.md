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