#include <stdio.h>
#include <stdlib.h>

typedef struct { char titulo[12]; int zona; } Eleitor;
typedef struct { Eleitor eleitor; int numero_voto; } Cedula; // struct aninhada

Cedula *adicionar(Cedula *v, int *n) { // aumenta o vetor com realloc e le o novo voto
    v = realloc(v, (*n + 1) * sizeof(Cedula));
    printf("Titulo, zona e numero do voto: ");
    scanf("%11s %d %d", v[*n].eleitor.titulo, &v[*n].eleitor.zona, &v[*n].numero_voto);
    (*n)++;
    return v;
}

Cedula *recuperar(int *n) { // le o arquivo inteiro de uma vez
    FILE *arq = fopen("urnas.bin", "rb");
    fseek(arq, 0, SEEK_END);
    long tamanho = ftell(arq);   // tamanho total em bytes
    rewind(arq);
    *n = tamanho / sizeof(Cedula);
    Cedula *v = malloc(tamanho); // aloca o espaco exato
    fread(v, sizeof(Cedula), *n, arq);
    fclose(arq);
    return v;
}

int main() {
    int n = 0, qtd;
    char opcao;
    Cedula *votos = NULL;

    do {
        votos = adicionar(votos, &n);
        printf("Adicionar outro? (s/n): ");
        scanf(" %c", &opcao);
    } while (opcao == 's');

    FILE *arq = fopen("urnas.bin", "wb");
    fwrite(votos, sizeof(Cedula), n, arq); // salva a lista completa
    fclose(arq);
    free(votos);

    votos = recuperar(&qtd);
    for (int i = 0; i < qtd; i++)
        printf("Titulo: %s | Zona: %d | Voto: %d\n", votos[i].eleitor.titulo, votos[i].eleitor.zona, votos[i].numero_voto);
    free(votos);
}