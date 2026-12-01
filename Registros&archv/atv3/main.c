#include <stdio.h>

typedef struct { int conta_corrente; char nome[50]; float saldo; } Cliente;

int main() {
    Cliente c;
    int conta;
    float valor;
    printf("Conta e valor (positivo = deposito, negativo = saque): ");
    scanf("%d %f", &conta, &valor);

    FILE *arq = fopen("clientes.bin", "rb+");
    while (fread(&c, sizeof(Cliente), 1, arq))
        if (c.conta_corrente == conta) {
            c.saldo += valor;
            fseek(arq, -(long)sizeof(Cliente), SEEK_CUR); // volta ao inicio do registro
            fwrite(&c, sizeof(Cliente), 1, arq);          // sobrescreve
            break;
        }
    fclose(arq);
}