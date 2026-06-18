#include <stdio.h>
#include <windows.h>

typedef struct {
    char produto[50];
    int quantidade;
    char localizacao[50];
    float valor_unitario;
} ItemInventario;

int main() {
    FILE *arquivo = fopen("inventario.csv", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    char linha[200];
    ItemInventario itens[100];
    int contador = 0;

    if (fgets(linha, sizeof(linha), arquivo) == NULL) {
        fclose(arquivo);
        return 1;
    }

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        char *token = strtok(linha, ",");
        if (token != NULL) strcpy(itens[contador].produto, token);

        token = strtok(NULL, ",");
        if (token != NULL) itens[contador].quantidade = atoi(token);

        token = strtok(NULL, ",");
        if (token != NULL) strcpy(itens[contador].localizacao, token);

        token = strtok(NULL, ",");
        if (token != NULL) itens[contador].valor_unitario = atof(token);

        contador++;
    }
    fclose(arquivo);

    printf("     ========\n");
    printf("%-15s %-12s %-15s %-15s\n", "Produto", "Quantidade", "Localizacao", "Total Estoque");
    printf("     ========\n");

    float valor_total_geral = 0;

    for (int i = 0; i < contador; i++) {
        float total_item = itens[i].quantidade * itens[i].valor_unitario;
        valor_total_geral += total_item;

        printf("%-15s %-12d %-15s R$ %-12.2f\n", 
               itens[i].produto, 
               itens[i].quantidade, 
               itens[i].localizacao, 
               total_item);
    }

    printf("     ========\n");
    printf("Valor Total do Inventario: R$ %.2f\n", valor_total_geral);

    return 0;
}