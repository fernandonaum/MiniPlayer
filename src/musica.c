
#include "musica.h"
#include <string.h>
#include <stdlib.h>

t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao) {
    if (titulo == NULL || artista == NULL) {
        return NULL;
    }

    if (strlen(titulo) >= sizeof(((t_musica *)0)->titulo) ||
        strlen(artista) >= sizeof(((t_musica *)0)->artista)) {
        return NULL;
    }

    t_musica *nova = malloc(sizeof(t_musica));

    if (nova == NULL) {
        return NULL;
    }

    nova->id = id;
    strcpy(nova->titulo, titulo);
    strcpy(nova->artista, artista);
    nova->duracao = duracao;

    return nova;
}

void musica_destruir(void *carga) {
    if (carga == NULL) {
        return;
    }

    free(carga);
}
