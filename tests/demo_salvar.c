#include <stdio.h>
#include <assert.h>

#include "persistencia.h"
#include "musica.h"
#include "lse.h"

int main(void) {
    t_lse *biblioteca = lse_criar();
    assert(biblioteca != NULL);

    t_musica *m1 = musica_criar(1, "Aquarela", "Toquinho", 240);
    t_musica *m2 = musica_criar(2, "Asa Branca", "Luiz Gonzaga", 180);
    t_musica *m3 = musica_criar(3, "Garota de Ipanema", "Tom Jobim", 300);

    assert(m1 && m2 && m3);

    assert(lse_inserir_fim(biblioteca, m1));
    assert(lse_inserir_fim(biblioteca, m2));
    assert(lse_inserir_fim(biblioteca, m3));

    if (!biblioteca_salvar(biblioteca, "data/biblioteca.txt")) {
        printf("Erro ao salvar biblioteca.\n");
        lse_destruir(biblioteca, musica_destruir);
        return 1;
    }

    printf("Biblioteca salva com sucesso!\n");
    printf("3 músicas gravadas em data/biblioteca.txt\n");

    lse_destruir(biblioteca, musica_destruir);

    return 0;
}