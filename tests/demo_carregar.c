
#include <stdio.h>
#include <assert.h>

#include "persistencia.h"
#include "musica.h"
#include "lse.h"

static void exibir_musica(void *carga) {
    t_musica *musica = carga;

    printf("ID: %d\n", musica->id);
    printf("Título: %s\n", musica->titulo);
    printf("Artista: %s\n", musica->artista);
    printf("Duração: %d segundos\n", musica->duracao);
    printf("-------------------------\n");
}

int main(void) {
    t_lse *biblioteca = biblioteca_carregar("data/biblioteca.txt");

    if (biblioteca == NULL) {
        printf("Erro ao carregar biblioteca.\n");
        return 1;
    }

    printf("Biblioteca recuperada com sucesso!\n");
    printf("Total de músicas: %d\n", lse_tamanho(biblioteca));
    printf("-------------------------\n");

    lse_percorrer(biblioteca, exibir_musica);

    lse_destruir(biblioteca, musica_destruir);

    return 0;
}
