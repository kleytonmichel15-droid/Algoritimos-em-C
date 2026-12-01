#include <stdio.h>
#include <stdlib.h>
#define N 10

void ordenar(int *vetor, int tamanho) {
    int i, j, aux;
    for (i = 0; i < tamanho - 1; i++)
        for (j = 0; j < tamanho - 1 - i; j++)
            if (*(vetor + j) > *(vetor + j + 1)) {
                aux = *(vetor + j);
                *(vetor + j) = *(vetor + j + 1);
                *(vetor + j + 1) = aux;
            }
}

void mostrar(int *vetor, int tamanho) {
    int i;
    for (i = 0; i < tamanho; i++) printf("%d ", *(vetor + i));
    printf("\n");
}

int main() {
    int i, qtdPositivosPares = 0, qtdNegativosImpares = 0;
    int *valores = malloc(N * sizeof(int));
    int *positivosPares = malloc(N * sizeof(int));
    int *negativosImpares = malloc(N * sizeof(int));

    for (i = 0; i < N; i++) {
        printf("Valor %d: ", i + 1);
        scanf("%d", valores + i);
        if (*(valores + i) > 0 && *(valores + i) % 2 == 0)
            *(positivosPares + qtdPositivosPares++) = *(valores + i);
        else if (*(valores + i) < 0 && *(valores + i) % 2 != 0)
            *(negativosImpares + qtdNegativosImpares++) = *(valores + i);
    }

    ordenar(positivosPares, qtdPositivosPares);
    ordenar(negativosImpares, qtdNegativosImpares);

    printf("\nPositivos e pares: ");
    mostrar(positivosPares, qtdPositivosPares);
    printf("Negativos e impares: ");
    mostrar(negativosImpares, qtdNegativosImpares);

    free(valores); free(positivosPares); free(negativosImpares);
    return 0;
}