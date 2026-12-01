#include <stdio.h>

typedef struct { int codigo; char nome[50]; float preco; } Produto;

int main() {
    Produto p[3];
    FILE *arq = fopen("estoque.txt", "w");
    for (int i = 0; i < 3; i++) {
        printf("Codigo, nome e preco do produto %d: ", i + 1);
        scanf("%d %49s %f", &p[i].codigo, p[i].nome, &p[i].preco);
        fprintf(arq, "%d %s %.2f\n", p[i].codigo, p[i].nome, p[i].preco); // uma linha por produto
    }
    fclose(arq);

    arq = fopen("estoque.txt", "r"); // reabre para leitura
    printf("\n%-8s%-20s%s\n", "Codigo", "Nome", "Preco");
    while (fscanf(arq, "%d %49s %f", &p[0].codigo, p[0].nome, &p[0].preco) == 3)
        printf("%-8d%-20s%.2f\n", p[0].codigo, p[0].nome, p[0].preco);
    fclose(arq);
}