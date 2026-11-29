#include <stdio.h>
#include <stdlib.h>
#include "MODELOS.h"
#include "FUNCOES.h"

int main(void) {
    Rede *rede = criaGrafo();

    // verifica se foi possível alocar memória para uma nova rede
    if (rede == NULL) {
        return 1;
    }

    // printf("Total: %i\nDia: %i\n", rede->total, rede->pessoas[0].dia);

    // libera a memória alocada para a rede
    free(rede); 
    return 0;
}