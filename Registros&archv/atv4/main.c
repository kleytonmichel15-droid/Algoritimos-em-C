#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int registro; int horas_aula; } Professor;

Professor *ler(int n) { // le tudo de volta em um novo array
    Professor *p = malloc(n * sizeof(Professor));
    FILE *arq = fopen("folha.dat", "rb");
    fread(p, sizeof(Professor), n, arq);
    fclose(arq);
    return p;
}

int main() {
    int n;
    printf("Quantos professores? ");
    scanf("%d", &n);

    Professor *prof = malloc(n * sizeof(Professor));
    void *buffer = malloc(n * sizeof(Professor));
    for (int i = 0; i < n; i++) {
        printf("Registro e horas_aula do professor %d: ", i + 1);
        scanf("%d %d", &prof[i].registro, &prof[i].horas_aula);
    }

    memcpy(buffer, prof, n * sizeof(Professor)); // copia o array para o buffer
    FILE *arq = fopen("folha.dat", "wb");
    fwrite(buffer, sizeof(Professor), n, arq);   // uma unica gravacao
    fclose(arq);

    Professor *lidos = ler(n);
    for (int i = 0; i < n; i++)
        printf("Registro: %d | Horas: %d\n", lidos[i].registro, lidos[i].horas_aula);
    free(prof); free(buffer); free(lidos);
}