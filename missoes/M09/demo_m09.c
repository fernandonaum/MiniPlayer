#include <stdio.h>
#include "player.h"

static void mostrar_estado(const t_player *p) {
    t_musica *atual = player_atual(p);
    t_musica *proxima = player_proxima(p);

    printf("Musica atual: %s\n",
           atual ? atual->titulo : "Nenhuma");

    printf("Proxima da fila: %s\n",
           proxima ? proxima->titulo : "Fila vazia");

    printf("-----------------------------\n");
}

int main(void) {
    t_musica *a = musica_criar(1, "Musica A", "Artista A", 180);
    t_musica *b = musica_criar(2, "Musica B", "Artista B", 200);
    t_musica *c = musica_criar(3, "Musica C", "Artista C", 220);

    t_player *p = player_criar();

    if (!a || !b || !c || !p) {
        printf("Erro ao criar os recursos.\n");
        goto finalizar;
    }

    printf("=== DEMONSTRACAO M09 ===\n\n");

    printf("1. Reproduzindo A\n");
    player_reproduzir(p, a);
    mostrar_estado(p);

    printf("2. Enfileirando B e C\n");
    player_enfileirar(p, b);
    player_enfileirar(p, c);
    mostrar_estado(p);

    printf("3. Executando proximo\n");
    player_proximo(p);
    mostrar_estado(p);

    printf("4. Executando anterior\n");
    player_anterior(p);
    mostrar_estado(p);

    printf("5. Executando proximo novamente\n");
    player_proximo(p);
    mostrar_estado(p);

    printf("6. Tentando avancar no historico\n");

    if (player_avancar(p) == 0) {
        printf("Avanco indisponivel: estado preservado.\n");
    }

    mostrar_estado(p);

    printf("=== FIM DA DEMONSTRACAO ===\n");

finalizar:
    player_destruir(p);

    musica_destruir(a);
    musica_destruir(b);
    musica_destruir(c);

    return 0;
}
