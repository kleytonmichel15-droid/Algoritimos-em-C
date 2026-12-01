#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#define N 4

typedef unsigned long long ull;

typedef struct {
    char nome[50];
    int idade, qtd;
    ull id;
    int *valores;
} Participante;

ull fatorial(int n) {
    ull r = 1;
    while (n > 1) r *= n--;
    return r;
}

ull potencia(ull base, int expoente) {
    ull r = 1;
    while (expoente-- > 0) r *= base;
    return r;
}

double mediaPonderada(int *valores, int qtd) {
    double soma = 0, pesos = 0;
    int i;
    for (i = 0; i < qtd; i++) {
        soma += *(valores + i) * (i + 1);
        pesos += i + 1;
    }
    return soma / pesos;
}

int main() {
    int i, j, tentativa = 0, duplicado, qtdLados = 0;
    double lados[2], diagonal = 0;
    Participante *p = malloc(N * sizeof(Participante)), aux;

    /* 1. cadastro */
    for (i = 0; i < N; i++) {
        printf("Participante %d - nome: ", i + 1);
        scanf(" %49[^\n]", (p + i)->nome);
        printf("Idade: ");
        scanf("%d", &(p + i)->idade);
        (p + i)->id = fatorial((p + i)->idade / 2);
    }

    /* 2. captura dos valores (matriz dinamica) */
    for (i = 0; i < N; i++) {
        printf("Quantos valores para %s? ", (p + i)->nome);
        scanf("%d", &(p + i)->qtd);
        (p + i)->valores = malloc((p + i)->qtd * sizeof(int));
        for (j = 0; j < (p + i)->qtd; j++) {
            printf("  Valor %d: ", j + 1);
            scanf("%d", (p + i)->valores + j);
            /* 5. dois primeiros valores nao negativos */
            if (*((p + i)->valores + j) >= 0 && qtdLados < 2)
                lados[qtdLados++] = *((p + i)->valores + j);
        }
    }

    /* IDs unicos: refaz com fatorial(idade/2) ^ qtd ate nao haver repeticao */
    do {
        int repetido[N] = {0};
        duplicado = 0;
        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++)
                if (i != j && (p + i)->id == (p + j)->id) repetido[i] = 1;
        for (i = 0; i < N; i++)
            if (repetido[i]) {
                duplicado = 1;
                if (tentativa >= 3) (p + i)->id += i + 1;   /* garante saida */
                else (p + i)->id = potencia(fatorial((p + i)->idade / 2),
                                            (p + i)->qtd * (tentativa + 1));
            }
        tentativa++;
    } while (duplicado);

    /* 3. ordem alfabetica (ID e valores acompanham o participante) */
    for (i = 0; i < N - 1; i++)
        for (j = 0; j < N - 1 - i; j++)
            if (strcmp((p + j)->nome, (p + j + 1)->nome) > 0) {
                aux = *(p + j);
                *(p + j) = *(p + j + 1);
                *(p + j + 1) = aux;
            }

    /* 5. diagonal */
    if (qtdLados == 2) {
        diagonal = sqrt(lados[0] * lados[0] + lados[1] * lados[1]);
        printf("\nDiagonal do retangulo: %.2f\n", diagonal);
    } else
        printf("\nNao foi possivel calcular a diagonal.\n");

    /* 4, 6 e 7. media ponderada e classificacao */
    printf("\n========== CLASSIFICACAO FINAL ==========\n\n");
    for (i = 0; i < N; i++) {
        double media = mediaPonderada((p + i)->valores, (p + i)->qtd);
        int tam = strlen((p + i)->nome);
        for (j = 0; j < tam; j++) putchar(toupper((p + i)->nome[j]));
        putchar(' ');
        for (j = tam + 1; j < 16; j++) putchar('.');
        printf(" (ID %llu, media %.2f) ", (p + i)->id, media);
        if (qtdLados < 2) printf("SEM CLASSIFICACAO\n");
        else if (media > diagonal) printf("ACIMA DA DIAGONAL\n");
        else if (media < diagonal) printf("ABAIXO DA DIAGONAL\n");
        else printf("SOBRE A DIAGONAL\n");
    }

    for (i = 0; i < N; i++) free((p + i)->valores);
    free(p);
    return 0;
}