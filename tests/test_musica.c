
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "musica.h"

int main(void) {
    t_musica *m = musica_criar(1, "Teste", "Artista", 180);

    assert(m != NULL);
    assert(m->id == 1);
    assert(strcmp(m->titulo, "Teste") == 0);
    assert(strcmp(m->artista, "Artista") == 0);
    assert(m->duracao == 180);

    musica_destruir(m);

    /* Teste de argumentos nulos */
    assert(musica_criar(1, NULL, "Artista", 180) == NULL);
    assert(musica_criar(1, "Teste", NULL, 180) == NULL);

    /* Teste de textos maiores que os vetores */
    char texto_longo[81];
    memset(texto_longo, 'A', 80);
    texto_longo[80] = '\0';

    assert(musica_criar(1, texto_longo, "Artista", 180) == NULL);
    assert(musica_criar(1, "Teste", texto_longo, 180) == NULL);

    /* Destruição de ponteiro nulo */
    musica_destruir(NULL);

    puts("test_musica: OK");
    return 0;
}
