#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int id; char cargo[30]; float salario; } Funcionario;

int main() {
    Funcionario *func = malloc(sizeof(Funcionario));
    Funcionario *backup = malloc(sizeof(Funcionario));

    printf("Id, cargo e salario: ");
    scanf("%d %29s %f", &func->id, func->cargo, &func->salario);

    memcpy(backup, func, sizeof(Funcionario)); // copia para o backup

    FILE *arq = fopen("backup_rh.bin", "wb");
    fwrite(backup, sizeof(Funcionario), 1, arq);
    fclose(arq);
    free(func);
    free(backup);
}