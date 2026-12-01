#include <stdio.h>
#include <stdlib.h>
#define N 15

int ehPrimo(int n) {
    for (int i = 2; i * i <= n; i++) if (n % i == 0) return 0;
    return n > 1;
}

int main() {
    int i, j, qtdDistintos = 0, soma = 0;
    int *numeros = malloc(N * sizeof(int)), *distintos = malloc(N * sizeof(int));
    int *vezes = calloc(N, sizeof(int)), *posicao = malloc(N * sizeof(int));   /* posicao = 1a aparicao */

    for (i = 0; i < N; i++) { printf("Numero %d: ", i + 1); scanf("%d", numeros + i); }

    /* a) ocorrencias */
    for (i = 0; i < N; i++) {
        for (j = 0; j < qtdDistintos && *(distintos + j) != *(numeros + i); j++);
        if (j == qtdDistintos) { *(distintos + qtdDistintos) = *(numeros + i); *(posicao + qtdDistintos++) = i + 1; }
        (*(vezes + j))++;
    }

    printf("\nNumero | Ocorrencias | Classificacao\n");
    for (i = 0; i < qtdDistintos; i++) {
        int v = *(vezes + i), primo = ehPrimo(*(distintos + i));
        printf("%6d | %11d | ", *(distintos + i), v);
        if (v == 1) printf("Nao repetido\n");
        else if (primo) printf("Primo - %s\n", v % 2 ? "impar" : "par");
        else printf("%s\n", v % 2 ? "Impar" : "Par");
        if (v > 1 && primo && v % 2) soma += v;   /* b) primo com ocorrencias impares */
    }

    /* b) cadastro dos animais */
    char (*animais)[50] = malloc(soma * sizeof(*animais));
    printf("\nSoma = %d\n", soma);
    for (i = 0; i < soma; i++) { printf("Animal %d: ", i + 1); scanf(" %49[^\n]", *(animais + i)); }

    /* c) e d) ocorrencias pares: posicao no vetor = animal */
    printf("\nSaida:\n");
    for (i = 0; i < qtdDistintos; i++)
        if (*(vezes + i) > 1 && *(vezes + i) % 2 == 0) {
            if (*(posicao + i) <= soma) printf("- %s\n", *(animais + *(posicao + i) - 1));
            else printf("- Nao existe correspondencia.\n");
        }

    free(numeros); free(distintos); free(vezes); free(posicao); free(animais);
    return 0;
}