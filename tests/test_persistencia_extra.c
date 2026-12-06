
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

#include "persistencia.h"
#include "musica.h"
#include "lse.h"

#define ARQUIVO "build/teste_persistencia_extra.txt"

int main(void) {
    char titulo[80];
    char artista[80];

    memset(titulo, 'T', 79);
    titulo[79] = '\0';

    memset(artista, 'A', 79);
    artista[79] = '\0';

    t_lse *biblioteca = lse_criar();
    assert(biblioteca != NULL);

    t_musica *musica = musica_criar(
        INT_MIN, titulo, artista, INT_MAX
    );

    assert(musica != NULL);
    assert(lse_inserir_fim(biblioteca, musica) == 1);

    assert(biblioteca_salvar(biblioteca, ARQUIVO) == 1);

    lse_destruir(biblioteca, musica_destruir);

    t_lse *recuperada = biblioteca_carregar(ARQUIVO);

    assert(recuperada != NULL);
    assert(lse_tamanho(recuperada) == 1);

    t_musica *resultado = lse_primeiro(recuperada);

    assert(resultado != NULL);
    assert(resultado->id == INT_MIN);
    assert(resultado->duracao == INT_MAX);
    assert(strcmp(resultado->titulo, titulo) == 0);
    assert(strcmp(resultado->artista, artista) == 0);

    lse_destruir(recuperada, musica_destruir);

    assert(remove(ARQUIVO) == 0);

    puts("Teste adicional M10: passou.");

    return 0;
}
