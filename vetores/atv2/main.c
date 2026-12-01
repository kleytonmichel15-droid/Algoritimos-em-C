#include <stdio.h>

int main() {
    int estoque[10];
    int i, maior, posMaior, mais20 = 0;
    int baixo = 0, esgotado = 0;

    // Leitura das quantidades
    for (i = 0; i < 10; i++) {
        printf("Quantidade do produto %d: ", i + 1);
        scanf("%d", &estoque[i]);
    }

    // a) Mostrar a quantidade de cada produto
    printf("\n--- Quantidade de cada produto ---\n");
    for (i = 0; i < 10; i++) {
        printf("Produto %d: %d unidade(s)\n", i + 1, estoque[i]);
    }

    // b) Estoque baixo (quantidade < 5)
    //    Obs.: produtos esgotados (0) são listados separadamente no item c
    printf("\n--- Produtos com estoque baixo (< 5) ---\n");
    for (i = 0; i < 10; i++) {
        if (estoque[i] > 0 && estoque[i] < 5) {
            printf("Produto %d (%d unidade(s))\n", i + 1, estoque[i]);
            baixo++;
        }
    }
    if (baixo == 0) {
        printf("Nenhum produto com estoque baixo.\n");
    }

    // c) Produtos esgotados (quantidade = 0)
    printf("\n--- Produtos esgotados ---\n");
    for (i = 0; i < 10; i++) {
        if (estoque[i] == 0) {
            printf("Produto %d\n", i + 1);
            esgotado++;
        }
    }
    if (esgotado == 0) {
        printf("Nenhum produto esgotado.\n");
    }

    // d) Contar produtos com mais de 20 unidades
    for (i = 0; i < 10; i++) {
        if (estoque[i] > 20) {
            mais20++;
        }
    }
    printf("\nProdutos com mais de 20 unidades: %d\n", mais20);

    // e) Produto com maior quantidade
    maior = estoque[0];
    posMaior = 0;
    for (i = 1; i < 10; i++) {
        if (estoque[i] > maior) {
            maior = estoque[i];
            posMaior = i;
        }
    }
    printf("\nProduto com maior estoque: Produto %d (%d unidades)\n", posMaior + 1, maior);

    return 0;
}