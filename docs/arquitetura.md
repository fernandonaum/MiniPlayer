# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| miniplayer | Simulação e integração | demais TADs |

## Diagrama de dependências
MiniPlayer → (LSE, Pilha, Fila) → LSE → t_elem interno.

## Decisões técnicas (preencher)
- Por que `void *`?
- Quem é dono das cargas?
- Como tratar referências compartilhadas?
- Quando adicionar ponteiro `fim`?

## M02
- Por que `void *`? Para a lista guardar qualquer tipo de dado (músicas, números), sem conhecer `t_musica`. Comparações e liberações específicas são feitas por funções recebidas como parâmetro (callbacks).
- Quem é dono das cargas? Quem as cria. A lista guarda só o ponteiro e não copia a carga. `lse_destruir(lista, NULL)` libera apenas os nós.
- Como tratar referências compartilhadas? A mesma música pode estar na biblioteca, no histórico e na fila, todas apontando para o mesmo objeto (sem cópia). A biblioteca é a dona: só ela libera a música. Histórico e fila guardam apenas referências e destroem a estrutura com `lse_destruir(lista, NULL)`, que libera os nós e não as cargas. Antes de liberar uma música da biblioteca, ela deve ser removida da fila e do histórico, para não deixar ponteiros soltos. Na M02 a lista é sempre vazia, então ainda não há referências compartilhadas; a regra fica registrada para as próximas missões.
- Ponteiro `fim`: adiado (otimização opcional da M08).

## M03
- Representação interna: a estrutura `t_elem`, que representa os nós da lista, é definida em `src/lse.c` e permanece interna à implementação. A estrutura `t_lse` é definida em `include/lse.h`.
- Percurso: `lse_percorrer` utiliza um callback para visitar cada carga na ordem dos nós.
- Destruição: `lse_destruir` libera os nós e a lista. Quando um callback é fornecido, ele também pode liberar as cargas.
- Inserção: `lse_inserir_inicio` adiciona um novo nó antes do primeiro elemento e atualiza o tamanho.

## M04
- Inserção no final: `lse_inserir_fim` percorre a lista até o último nó e adiciona o novo elemento. A operação tem custo O(n).
- Busca: `lse_buscar` utiliza um callback comparador para localizar a primeira carga correspondente, sem modificar a lista.
- Remoção: `lse_remover` remove somente a primeira ocorrência encontrada e reencadeia os nós.
- Remoção do início: `lse_remover_inicio` atualiza o ponteiro `inicio`, libera o nó removido e decrementa o tamanho.
- Gerenciamento de memória: as funções de remoção liberam somente os nós. A responsabilidade pela liberação das cargas permanece com quem as criou.

## M05
- Inserção ordenada: `lse_inserir_ordenado` utiliza um callback comparador para localizar a posição correta do novo elemento, mantendo a lista ordenada.
- Encadeamento: utiliza os ponteiros `ant` e `cam` para localizar a posição de inserção e realizar o encadeamento do novo nó.
- Estabilidade: elementos com valores iguais são inseridos após os elementos equivalentes já existentes, preservando a ordem de chegada.
- Complexidade: a operação tem custo O(n) no pior caso e espaço auxiliar O(1).
- Gerenciamento de memória: a função aloca somente o novo nó. A responsabilidade pela liberação da carga permanece com quem a criou.


## M07
- Representação interna: o TAD `t_player` mantém uma referência para a música atual (`t_musica *atual`) e duas pilhas independentes: `historico` e `avanco`.
- Composição: o player utiliza exclusivamente a interface pública de `pilha.h`, sem acessar a representação interna da pilha ou da LSE.
- Reprodução: quando uma música diferente é selecionada, a música atual é transferida para o histórico, a nova música passa a ser a atual e a pilha de avanço é esvaziada.
- Navegação: `player_anterior` transfere a música atual para o avanço e recupera a última música do histórico. `player_avancar` realiza a operação inversa.
- Referências compartilhadas: o player não é proprietário das músicas. Ele armazena apenas referências, portanto, ao destruir o player, libera somente as duas pilhas e a estrutura do controlador.
- Independência: cada instância de `t_player` possui suas próprias pilhas, sem compartilhar o estado de navegação com outros players.
- Complexidade: anterior e avançar possuem custo O(1). Reproduzir outra música pode custar O(k), devido à limpeza da pilha de avanço, sendo k o número de elementos nela.

## M08
- Representação interna da fila: o TAD `t_fila` mantém uma referência para uma LSE (`t_lse *lista`), utilizando composição.
- Enfileiramento: `fila_enfileirar` delega a inserção para `lse_inserir_fim`, mantendo a política FIFO.
- Desenfileiramento: `fila_desenfileirar` utiliza `lse_remover_inicio`, removendo o elemento mais antigo.
- Consulta: `fila_frente` utiliza `lse_primeiro` sem remover o elemento.
- Destruição: `fila_destruir` delega a liberação para `lse_destruir`, podendo utilizar um callback para destruir as cargas restantes.
- Otimização da LSE: foi adicionado o ponteiro `fim` à representação de `t_lse`, permitindo acessar diretamente o último nó.
- Invariantes: lista vazia possui `inicio` e `fim` iguais a NULL; lista com um elemento possui `inicio == fim`; em listas não vazias, `fim->prox == NULL`.
- Complexidade: `lse_inserir_fim` passou de O(n) para O(1). Consequentemente, `fila_enfileirar` também passou de O(n) para O(1). As operações de busca e inserção ordenada continuam O(n) no pior caso.
- Gerenciamento de memória: a fila libera seus nós e sua estrutura, enquanto as cargas são liberadas somente quando um callback é fornecido.
