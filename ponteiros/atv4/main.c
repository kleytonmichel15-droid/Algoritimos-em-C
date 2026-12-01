#include <stdio.h>
#include <stdlib.h>
#define N 5

/* soma dos 'termos' primeiros termos de Fibonacci (1, 1, 2, 3, 5...) */
long long somaFibonacci(int termos) {
    long long anterior = 0, atual = 1, soma = 0, proximo;
    int i;
    for (i = 0; i < termos; i++) {
        soma += atual;
        proximo = anterior + atual;
        anterior = atual;
        atual = proximo;
    }
    return soma;
}

int ehPrimo(long long numero) {
    long long i;
    if (numero < 2) return 0;
    for (i = 2; i * i <= numero; i++)
        if (numero % i == 0) return 0;
    return 1;
}

int main() {
    int i, termos;
    double media = 0;
    char (*nomes)[50] = malloc(N * sizeof(*nomes));
    long long *resultados = malloc(N * sizeof(long long));
    int *premiado = calloc(N, sizeof(int));
    int vencedor[3] = {-1, -1, -1};

    for (i = 0; i < N; i++) {
        printf("Apostador %d - nome: ", i + 1);
        scanf(" %49[^\n]", *(nomes + i));
        do {
            printf("Numero de termos (1 a 60): ");
            scanf("%d", &termos);
        } while (termos < 1 || termos > 60);
        *(resultados + i) = somaFibonacci(termos);
        media += *(resultados + i);
    }
    media /= N;

    /* 1o lugar: maior resultado primo */
    for (i = 0; i < N; i++)
        if (ehPrimo(*(resultados + i)) &&
            (vencedor[0] == -1 || *(resultados + i) > *(resultados + vencedor[0])))
            vencedor[0] = i;
    if (vencedor[0] != -1) *(premiado + vencedor[0]) = 1;

    /* 2o lugar: maior resultado par entre os nao premiados */
    for (i = 0; i < N; i++)
        if (!*(premiado + i) && *(resultados + i) % 2 == 0 &&
            (vencedor[1] == -1 || *(resultados + i) > *(resultados + vencedor[1])))
            vencedor[1] = i;
    if (vencedor[1] != -1) *(premiado + vencedor[1]) = 1;

    /* 3o lugar: maior resultado acima da media entre os nao premiados */
    for (i = 0; i < N; i++)
        if (!*(premiado + i) && *(resultados + i) > media &&
            (vencedor[2] == -1 || *(resultados + i) > *(resultados + vencedor[2])))
            vencedor[2] = i;

    printf("\nVencedores:\n");
    for (i = 0; i < 3; i++) {
        printf("%do lugar: ", i + 1);
        if (vencedor[i] != -1) printf("%s\n", *(nomes + vencedor[i]));
        else printf("sem vencedor\n");
    }

    free(nomes); free(resultados); free(premiado);
    return 0;
}