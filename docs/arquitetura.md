# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| miniplayer | Simulação e integração | demais TADs |
| persistencia | Salvamento e carregamento da biblioteca | lse, musica e biblioteca padrão |

## Diagrama de dependências
MiniPlayer → (LSE, Pilha, Fila, Persistência)
Pilha → LSE
Fila → LSE
Persistência → (LSE, Música, biblioteca padrão)
LSE → t_elem interno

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

## M06
- Composição: `t_pilha` contém uma LSE (`t_lse *lista`) e delega todas as operações à interface pública da lista, sem acessar `t_elem` nem reimplementar encadeamento. Composição reutiliza o código já testado da lista; duplicar a implementação criaria um segundo encadeamento para manter e para corrigir.
- Política LIFO: o topo da pilha é o início da lista. Exemplo: empilhar A, B e C deixa `C → B → A`; consultar o topo mostra C sem alterar a pilha; desempilhar devolve C; empilhar D resulta em `D → B → A`. A ordem de saída restante é D, B, A. Esse cenário é verificado pelo teste `intercalacao`.
- Campo `altura`: a pilha mantém, além da lista, o contador `altura`, definido em aula. Ele é incrementado em `pilha_empilhar` somente quando a lista confirma a inserção e decrementado em `pilha_desempilhar`. Como duplica o `tamanho` da lista, é preciso mantê-lo sincronizado em toda operação que altera a pilha. Por ser privado, só é exercitado indiretamente pelos testes, por meio do comportamento da interface pública.
- Propriedade das cargas: a pilha não copia nem assume a propriedade das cargas. No histórico, as músicas pertencem à biblioteca; por isso a pilha é destruída com callback `NULL`, e a destruição não libera as músicas. Se a pilha possuir cargas alocadas com propriedade exclusiva, o callback pode liberá-las.
- Consulta do topo: `pilha_topo` não remove a carga, pois consultar não deve alterar o estado da pilha nem transferir a responsabilidade pela carga.
- Remoção no fim: inserir e remover no início da LSE só alteram o ponteiro `inicio`, por isso são O(1). Remover no fim exigiria percorrer a lista até o penúltimo nó, com custo O(n), mesmo com o ponteiro `fim`, pois a lista é simplesmente encadeada.
- Independência: cada pilha possui sua própria lista, sem compartilhar estado com outras instâncias.
- Complexidade: `pilha_criar` O(1); `pilha_empilhar`, `pilha_desempilhar` e `pilha_topo` O(1); `pilha_destruir` O(n), desconsiderando o custo do callback.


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

## M09
- Representação interna: o TAD `t_player` passou a manter uma fila de reprodução (`t_fila *fila`), além da música atual e das pilhas de histórico e avanço. A fila permanece privada em `src/player.c`.
- Composição: o player utiliza exclusivamente as interfaces públicas de `pilha.h` e `fila.h`, sem acessar suas representações internas ou os nós da LSE.
- Enfileiramento: `player_enfileirar` adiciona uma referência de música ao final da fila, mantendo a política FIFO e permitindo duplicatas, sem alterar a música atual ou as pilhas.
- Consulta: `player_proxima` utiliza `fila_frente` para consultar a próxima música sem removê-la da fila.
- Reprodução da fila: `player_proximo` consulta a primeira música da fila, utiliza `player_reproduzir` para realizar a reprodução e, somente após o sucesso, remove a entrada com `fila_desenfileirar`.
- Independência: as operações `player_anterior`, `player_avancar` e `player_reproduzir` não consomem elementos da fila de reprodução. A fila e as pilhas possuem responsabilidades distintas.
- Referências duplicadas: quando a próxima música da fila já é a música atual, apenas uma entrada da fila é consumida, sem modificar as pilhas de histórico e avanço.
- Tratamento de falhas: a música é retirada da fila somente após o sucesso da reprodução, preservando a fila e o estado anterior em caso de falha de alocação. Na criação do player, caso alguma estrutura não seja alocada, os recursos já alocados são liberados.
- Gerenciamento de memória: o player não é proprietário das músicas. A destruição libera as duas pilhas, a fila e a estrutura do controlador, sem liberar as músicas pertencentes à biblioteca.
- Complexidade: `player_enfileirar` e `player_proxima` possuem custo O(1). `player_proximo` possui custo O(k+1), sendo k o número de elementos da pilha de avanço a serem removidos. As operações anterior e avançar permanecem O(1). A destruição possui custo O(h+a+q+1), sendo h o tamanho do histórico, a o tamanho do avanço e q o tamanho da fila.

### Simulação das operações

Histórico e avanço: base → topo; fila: frente → fim.

| Ação | Histórico | Atual | Avanço | Fila |
|---|---|---|---|---|
| Reproduzir A | — | A | — | — |
| Enfileirar B, C | — | A | — | B, C |
| Próximo | A | B | — | C |
| Anterior | — | A | B | C |
| Próximo | A | C | — | — |
| Avançar | A | C | — | — |

A última operação falha sem alterar o estado do player, pois a pilha de avanço foi esvaziada ao reproduzir a música C. A simulação representa o comportamento esperado da integração entre a fila de reprodução e as pilhas de navegação.

 
## M10 — Persistência da biblioteca

- Novo módulo: foi criado o módulo `persistencia`, responsável por salvar a biblioteca em arquivo textual e reconstruí-la posteriormente.
- Separação de responsabilidades: o módulo de persistência utiliza exclusivamente a interface pública da LSE, sem acessar diretamente os nós internos.
- Formato do arquivo: cada música é armazenada em uma linha com quatro campos separados por ponto e vírgula: ID, título, artista e duração em segundos.
- Salvamento: `biblioteca_salvar` valida todos os registros antes de abrir o arquivo para escrita, percorre a LSE utilizando `lse_percorrer` e grava os dados com `fprintf`.
- Callback de escrita: como o callback recebe somente a carga, foi utilizado um contexto privado temporário contendo o ponteiro do arquivo e um indicador de erro.
- Carregamento: `biblioteca_carregar` lê o arquivo, valida os campos, converte os números com `strtol`, cria as músicas com `musica_criar` e insere os registros no final da lista.
- Preservação dos dados: a ordem original e as músicas duplicadas são mantidas. São aceitos arquivos com LF, CRLF e última linha sem quebra.
- Tratamento de erros: registros inválidos, falhas de leitura, fechamento ou inserção provocam a destruição da lista parcial e a liberação das músicas já alocadas.
- Propriedade: a biblioteca reconstruída passa a ser proprietária das músicas. O módulo de persistência não modifica a biblioteca original durante o salvamento.
- Limites: fila, histórico e música atual continuam temporários e não são persistidos.
- Complexidade: salvamento O(n), carregamento O(n) e destruição da lista parcial O(n), considerando n músicas e campos de tamanho limitado. A memória auxiliar é O(1), além da memória ocupada pela lista reconstruída.
- Limitações: a solução utiliza contexto estático e é sequencial, não reentrante e não thread-safe.

## M11 — Integração e validação final

- Integração: foi criado um teste próprio para verificar o funcionamento conjunto da biblioteca, do Player, das pilhas, da fila e da persistência.
- Navegação: foram testadas as operações de reprodução, histórico, avanço e reprodução pela fila.
- Persistência: foi verificado o salvamento e o carregamento da biblioteca, preservando a quantidade, a ordem e os dados das músicas.
- Gerenciamento de memória: o teste verifica a destruição do Player e das bibliotecas sem liberar indevidamente referências compartilhadas.
- Validação: o teste de integração foi executado junto às missões anteriores e também com AddressSanitizer e UndefinedBehaviorSanitizer.
- Identificação de músicas: a aplicação permite IDs duplicados. Para distinguir músicas com o mesmo ID, utiliza a combinação de ID e número da ocorrência.
- Ocorrência: representa a posição da música entre os registros que possuem aquele ID, respeitando a ordem da biblioteca.
- Seleção: foi criada a função auxiliar `selecionar_musica`, reutilizada nas operações de busca, reprodução e enfileiramento.
- Compatibilidade: a implementação utiliza a interface pública da LSE, sem modificar o TAD ou sua função `lse_buscar`.
- Complexidade: a seleção percorre a biblioteca até encontrar a ocorrência solicitada, com custo O(n) no pior caso.
