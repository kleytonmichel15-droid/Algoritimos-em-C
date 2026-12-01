#include <stdio.h>
#include <stdlib.h>
#define N 5

/* soma dos 'termos' primeiros termos de Fibonacci (1, 1, 2, 3, 5...) */
long long somaFibonacci(int termos) {
    long long anterior = 0, atual = 1, soma = 0, proximo;
    while (termos--) { soma += atual; proximo = anterior + atual; anterior = atual; atual = proximo; }
    return soma;
}

int ehPrimo(long long n) {
    for (long long i = 2; i * i <= n; i++) if (n % i == 0) return 0;
    return n > 1;
}

int main() {
    int i, k, termos, vencedor[3] = {-1, -1, -1};
    double media = 0;
    char (*nomes)[50] = malloc(N * sizeof(*nomes));
    long long *resultados = malloc(N * sizeof(long long));
    int *premiado = calloc(N, sizeof(int));

    for (i = 0; i < N; i++) {
        printf("Apostador %d - nome: ", i + 1);
        scanf(" %49[^\n]", *(nomes + i));
        do { printf("Numero de termos (1 a 60): "); scanf("%d", &termos); } while (termos < 1 || termos > 60);
        media += *(resultados + i) = somaFibonacci(termos);
    }
    media /= N;

    /* 1o lugar: maior primo; 2o: maior par; 3o: maior acima da media (entre os nao premiados) */
    for (k = 0; k < 3; k++) {
        for (i = 0; i < N; i++)
            if (!*(premiado + i) && (k == 0 ? ehPrimo(*(resultados + i)) : k == 1 ? *(resultados + i) % 2 == 0 : *(resultados + i) > media)
                && (vencedor[k] == -1 || *(resultados + i) > *(resultados + vencedor[k])))
                vencedor[k] = i;
        if (vencedor[k] != -1) *(premiado + vencedor[k]) = 1;
    }

    printf("\nVencedores:\n");
    for (k = 0; k < 3; k++) {
        printf("%do lugar: ", k + 1);
        if (vencedor[k] != -1) printf("%s\n", *(nomes + vencedor[k]));
        else printf("sem vencedor\n");
    }

    free(nomes); free(resultados); free(premiado);
    return 0;
}