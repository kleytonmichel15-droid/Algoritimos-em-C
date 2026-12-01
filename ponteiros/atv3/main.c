#include <stdio.h>
#include <stdlib.h>
#define N 15

int ehPrimo(int numero) {
    int i;
    if (numero < 2) return 0;
    for (i = 2; i * i <= numero; i++)
        if (numero % i == 0) return 0;
    return 1;
}

int main() {
    int i, j, qtdDistintos = 0, soma = 0;
    int *numeros = malloc(N * sizeof(int));
    int *distintos = malloc(N * sizeof(int));
    int *vezes = calloc(N, sizeof(int));
    int *posicao = malloc(N * sizeof(int));   /* 1a posicao no vetor */

    for (i = 0; i < N; i++) {
        printf("Numero %d: ", i + 1);
        scanf("%d", numeros + i);
    }

    /* a) ocorrencias */
    for (i = 0; i < N; i++) {
        for (j = 0; j < qtdDistintos; j++)
            if (*(distintos + j) == *(numeros + i)) break;
        if (j == qtdDistintos) {
            *(distintos + qtdDistintos) = *(numeros + i);
            *(posicao + qtdDistintos) = i + 1;
            qtdDistintos++;
        }
        (*(vezes + j))++;
    }

    printf("\nNumero | Ocorrencias | Classificacao\n");
    for (i = 0; i < qtdDistintos; i++) {
        int v = *(vezes + i), primo = ehPrimo(*(distintos + i));
        printf("%6d | %11d | ", *(distintos + i), v);
        if (v == 1) printf("Nao repetido\n");
        else if (primo) printf("Primo - %s\n", v % 2 ? "impar" : "par");
        else printf("%s\n", v % 2 ? "Impar" : "Par");

        /* b) primo com ocorrencias impares */
        if (v > 1 && primo && v % 2) soma += v;
    }

    /* b) cadastro dos animais */
    char (*animais)[50] = malloc(soma * sizeof(*animais));
    printf("\nSoma = %d\n", soma);
    for (i = 0; i < soma; i++) {
        printf("Animal %d: ", i + 1);
        scanf(" %49[^\n]", *(animais + i));
    }

    /* c) e d) ocorrencias pares: posicao no vetor = animal */
    printf("\nSaida:\n");
    for (i = 0; i < qtdDistintos; i++)
        if (*(vezes + i) > 1 && *(vezes + i) % 2 == 0) {
            if (*(posicao + i) <= soma)
                printf("- %s\n", *(animais + *(posicao + i) - 1));
            else
                printf("- Nao existe correspondencia.\n");
        }

    free(numeros); free(distintos); free(vezes); free(posicao); free(animais);
    return 0;
}