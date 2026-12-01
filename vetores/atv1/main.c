#include <stdio.h>

int main() {
    int vetor[10];
    int i, numero, contador = 0;

    // Leitura dos 10 números
    for (i = 0; i < 10; i++) {
        printf("Digite o numero %d: ", i + 1);
        scanf("%d", &vetor[i]);
    }

    // Número a pesquisar
    printf("\nDigite um numero para pesquisar: ");
    scanf("%d", &numero);

    // Conta as ocorrências
    for (i = 0; i < 10; i++) {
        if (vetor[i] == numero) {
            contador++;
        }
    }

    // Resultado
    if (contador == 0) {
        printf("\nO numero %d nao foi encontrado.\n", numero);
    } else {
        printf("\nO numero %d foi encontrado %d vez(es).\n", numero, contador);
        printf("Posicoes: ");
        for (i = 0; i < 10; i++) {
            if (vetor[i] == numero) {
                printf("%d ", i);
            }
        }
        printf("\n");
    }

    return 0;
}