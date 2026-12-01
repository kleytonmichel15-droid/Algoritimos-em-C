#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 12

typedef struct { char nome[50]; float preco; } Produto;

int main() {
    int i, j, aux, qtdDistintos = 0, qtdImpares = 0, qtdPares = 0;
    int *numeros = malloc(N * sizeof(int));
    int *distintos = malloc(N * sizeof(int));
    int *vezes = calloc(N, sizeof(int));

    for (i = 0; i < N; i++) {
        printf("Numero %d: ", i + 1);
        scanf("%d", numeros + i);
    }

    /* a) conta as ocorrencias de cada numero */
    for (i = 0; i < N; i++) {
        for (j = 0; j < qtdDistintos; j++)
            if (*(distintos + j) == *(numeros + i)) break;
        if (j == qtdDistintos) *(distintos + qtdDistintos++) = *(numeros + i);
        (*(vezes + j))++;
    }

    /* b) e c) separa por ocorrencia impar e par */
    int *impares = malloc(qtdDistintos * sizeof(int));
    int *pares = malloc(qtdDistintos * sizeof(int));
    for (i = 0; i < qtdDistintos; i++) {
        if (*(vezes + i) % 2) *(impares + qtdImpares++) = *(distintos + i);
        else *(pares + qtdPares++) = *(distintos + i);
    }

    /* c) pares em ordem decrescente */
    for (i = 0; i < qtdPares - 1; i++)
        for (j = 0; j < qtdPares - 1 - i; j++)
            if (*(pares + j) < *(pares + j + 1)) {
                aux = *(pares + j);
                *(pares + j) = *(pares + j + 1);
                *(pares + j + 1) = aux;
            }

    /* d) cadastro dos produtos */
    Produto *produtos = malloc(qtdImpares * sizeof(Produto));
    Produto temp;
    for (i = 0; i < qtdImpares; i++) {
        printf("Produto %d (comprar %d) - nome: ", i + 1, *(impares + i));
        scanf(" %49[^\n]", (produtos + i)->nome);
        printf("Preco unitario: ");
        scanf("%f", &(produtos + i)->preco);
    }

    /* e) ordem alfabetica */
    for (i = 0; i < qtdImpares - 1; i++)
        for (j = 0; j < qtdImpares - 1 - i; j++)
            if (strcmp((produtos + j)->nome, (produtos + j + 1)->nome) > 0) {
                temp = *(produtos + j);
                *(produtos + j) = *(produtos + j + 1);
                *(produtos + j + 1) = temp;
            }

    printf("\nNumeros informados: ");
    for (i = 0; i < N; i++) printf("%d ", *(numeros + i));

    printf("\n\nNumero e quantidade de vezes:\n");
    for (i = 0; i < qtdDistintos; i++)
        printf("%d -> %d vez(es)\n", *(distintos + i), *(vezes + i));

    printf("\nProdutos (ordem alfabetica):\n");
    for (i = 0; i < qtdImpares; i++)
        printf("%s - R$ %.2f\n", (produtos + i)->nome, (produtos + i)->preco);

    printf("\nOcorrencia par (decrescente): ");
    for (i = 0; i < qtdPares; i++) printf("%d ", *(pares + i));
    printf("\n");

    free(numeros); free(distintos); free(vezes);
    free(impares); free(pares); free(produtos);
    return 0;
}