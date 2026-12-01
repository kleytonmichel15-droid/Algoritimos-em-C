#include <stdio.h>
#include <stdlib.h>
#define N 10

int crescente(const void *a, const void *b) { return *(int *)a - *(int *)b; }

int main() {
    int i, qtdPP = 0, qtdNI = 0;
    int *valores = malloc(N * sizeof(int)), *positivosPares = malloc(N * sizeof(int)), *negativosImpares = malloc(N * sizeof(int));

    for (i = 0; i < N; i++) {
        printf("Valor %d: ", i + 1);
        scanf("%d", valores + i);
        if (*(valores + i) > 0 && *(valores + i) % 2 == 0) *(positivosPares + qtdPP++) = *(valores + i);
        else if (*(valores + i) < 0 && *(valores + i) % 2 != 0) *(negativosImpares + qtdNI++) = *(valores + i);
    }
    qsort(positivosPares, qtdPP, sizeof(int), crescente);
    qsort(negativosImpares, qtdNI, sizeof(int), crescente);

    printf("\nPositivos e pares: ");
    for (i = 0; i < qtdPP; i++) printf("%d ", *(positivosPares + i));
    printf("\nNegativos e impares: ");
    for (i = 0; i < qtdNI; i++) printf("%d ", *(negativosImpares + i));

    free(valores); free(positivosPares); free(negativosImpares);
    return 0;
}