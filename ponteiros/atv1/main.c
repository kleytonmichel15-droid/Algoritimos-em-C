#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 12

typedef struct { char nome[50]; float preco; } Produto;

int decrescente(const void *a, const void *b) { return *(int *)b - *(int *)a; }
int alfabetica(const void *a, const void *b) { return strcmp(((Produto *)a)->nome, ((Produto *)b)->nome); }

int main() {
    int i, j, qtdDistintos = 0, qtdImpares = 0, qtdPares = 0;
    int *numeros = malloc(N * sizeof(int)), *distintos = malloc(N * sizeof(int)), *vezes = calloc(N, sizeof(int));

    for (i = 0; i < N; i++) { printf("Numero %d: ", i + 1); scanf("%d", numeros + i); }

    /* a) conta as ocorrencias de cada numero */
    for (i = 0; i < N; i++) {
        for (j = 0; j < qtdDistintos && *(distintos + j) != *(numeros + i); j++);
        if (j == qtdDistintos) *(distintos + qtdDistintos++) = *(numeros + i);
        (*(vezes + j))++;
    }

    /* b) e c) separa por ocorrencia impar e par (pares em ordem decrescente) */
    int *impares = malloc(qtdDistintos * sizeof(int)), *pares = malloc(qtdDistintos * sizeof(int));
    for (i = 0; i < qtdDistintos; i++)
        if (*(vezes + i) % 2) *(impares + qtdImpares++) = *(distintos + i);
        else *(pares + qtdPares++) = *(distintos + i);
    qsort(pares, qtdPares, sizeof(int), decrescente);

    /* d) cadastro dos produtos e e) ordem alfabetica */
    Produto *produtos = malloc(qtdImpares * sizeof(Produto));
    for (i = 0; i < qtdImpares; i++) {
        printf("Produto %d (comprar %d) - nome: ", i + 1, *(impares + i));
        scanf(" %49[^\n]", (produtos + i)->nome);
        printf("Preco unitario: ");
        scanf("%f", &(produtos + i)->preco);
    }
    qsort(produtos, qtdImpares, sizeof(Produto), alfabetica);

    printf("\nNumeros informados: ");
    for (i = 0; i < N; i++) printf("%d ", *(numeros + i));
    printf("\n\nNumero e quantidade de vezes:\n");
    for (i = 0; i < qtdDistintos; i++) printf("%d -> %d vez(es)\n", *(distintos + i), *(vezes + i));
    printf("\nProdutos (ordem alfabetica):\n");
    for (i = 0; i < qtdImpares; i++) printf("%s - R$ %.2f\n", (produtos + i)->nome, (produtos + i)->preco);
    printf("\nOcorrencia par (decrescente): ");
    for (i = 0; i < qtdPares; i++) printf("%d ", *(pares + i));

    free(numeros); free(distintos); free(vezes); free(impares); free(pares); free(produtos);
    return 0;
}