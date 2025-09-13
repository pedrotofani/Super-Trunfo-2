#include <stdio.h>
#include <string.h>


#define ATR_POP   1
#define ATR_AREA  2
#define ATR_PIB   3
#define ATR_DENS  4
#define ATR_PIBPC 5
#define ATR_PT    6   


#define ATRIBUTO_COMPARACAO ATR_DENS


typedef struct {
    char estado[3];            
    char codigo[4];            
    long long populacao;       
    double area;               
    double pib;               
    int pontosTuristicos;     
    double densidade;          
    double pibPerCapita;       
} Carta;

void lerCarta(Carta *c, int indice) {
    printf("\n=== CADASTRO DA CARTA %d ===\n", indice);
    printf("Estado (UF, 2 letras): ");
    scanf(" %2s", c->estado);

    printf("Codigo da carta (ex.: A01): ");
    scanf(" %3s", c->codigo);

    printf("Nome da cidade: ");
    scanf(" %49[^\n]", c->nome);

    printf("Populacao (inteiro): ");
    scanf(" %lld", &c->populacao);

    printf("Area em km2 (ex.: 1521.11): ");
    scanf(" %lf", &c->area);

    printf("PIB (ex.: 123456.78): ");
    scanf(" %lf", &c->pib);

    printf("Numero de pontos turisticos: ");
    scanf(" %d", &c->pontosTuristicos);


    if (c->area > 0.0) c->densidade = (double)c->populacao / c->area;
    else c->densidade = 0.0;

    if (c->populacao > 0) c->pibPerCapita = c->pib / (double)c->populacao;
    else c->pibPerCapita = 0.0;
}

void imprimirCarta(const Carta *c, int indice) {
    printf("\n--- CARTA %d ---\n", indice);
    printf("Estado: %s\n", c->estado);
    printf("Codigo: %s\n", c->codigo);
    printf("Cidade: %s\n", c->nome);
    printf("Populacao: %lld\n", c->populacao);
    printf("Area (km2): %.2f\n", c->area);
    printf("PIB: %.2f\n", c->pib);
    printf("Pontos Turisticos: %d\n", c->pontosTuristicos);
    printf("Densidade (hab/km2): %.2f\n", c->densidade);
    printf("PIB per capita: %.2f\n", c->pibPerCapita);
}

int main(void) {
    Carta c1, c2;
    double v1 = 0.0, v2 = 0.0;
    char nomeAtributo[40] = "";

    
    lerCarta(&c1, 1);
    lerCarta(&c2, 2);

    
    printf("\n================= RESUMO DAS CARTAS =================\n");
    imprimirCarta(&c1, 1);
    imprimirCarta(&c2, 2);

    
    if (ATRIBUTO_COMPARACAO == ATR_POP) {
        strcpy(nomeAtributo, "Populacao (maior vence)");
        v1 = (double)c1.populacao;
        v2 = (double)c2.populacao;
    } else if (ATRIBUTO_COMPARACAO == ATR_AREA) {
        strcpy(nomeAtributo, "Area (maior vence)");
        v1 = c1.area;
        v2 = c2.area;
    } else if (ATRIBUTO_COMPARACAO == ATR_PIB) {
        strcpy(nomeAtributo, "PIB (maior vence)");
        v1 = c1.pib;
        v2 = c2.pib;
    } else if (ATRIBUTO_COMPARACAO == ATR_DENS) {
        strcpy(nomeAtributo, "Densidade Populacional (MENOR vence)");
        v1 = c1.densidade;
        v2 = c2.densidade;
    } else if (ATRIBUTO_COMPARACAO == ATR_PIBPC) {
        strcpy(nomeAtributo, "PIB per capita (maior vence)");
        v1 = c1.pibPerCapita;
        v2 = c2.pibPerCapita;
    } else if (ATRIBUTO_COMPARACAO == ATR_PT) {
        strcpy(nomeAtributo, "Pontos Turisticos (maior vence)");
        v1 = (double)c1.pontosTuristicos;
        v2 = (double)c2.pontosTuristicos;
    } else {
        printf("\n[Aviso] ATRIBUTO_COMPARACAO invalido. Ajuste no topo do codigo.\n");
        return 1;
    }

   
    int vencedor = 0; 
    int atributoEhDensidade = (ATRIBUTO_COMPARACAO == ATR_DENS);

    if (atributoEhDensidade) {
        if (v1 < v2) vencedor = 1;
        else if (v2 < v1) vencedor = 2;
        else vencedor = 0;
    } else {
        if (v1 > v2) vencedor = 1;
        else if (v2 > v1) vencedor = 2;
        else vencedor = 0;
    }

    printf("\n================= COMPARACAO =================\n");
    printf("Atributo escolhido: %s\n", nomeAtributo);
    printf("Valor - Carta 1: %.2f\n", v1);
    printf("Valor - Carta 2: %.2f\n", v2);

    if (vencedor == 1) {
        printf("\n>>> Resultado: CARTA 1 VENCEU! <<<\n");
        printf("Cidade vencedora: %s (%s - %s)\n", c1.nome, c1.estado, c1.codigo);
    } else if (vencedor == 2) {
        printf("\n>>> Resultado: CARTA 2 VENCEU! <<<\n");
        printf("Cidade vencedora: %s (%s - %s)\n", c2.nome, c2.estado, c2.codigo);
    } else {
        printf("\n>>> Resultado: EMPATE! <<<\n");
    }

    printf("=====================================================\n");
    return 0;
}
