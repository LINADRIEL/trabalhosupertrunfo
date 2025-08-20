#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>


#define QTD_ATRIBUTOS 7
#define QTD_CARTAS 4

const char *atributos[QTD_ATRIBUTOS] = {
    "População",
    "PIB (em bilhões)",
    "Área (km²)",
    "Pontos Turísticos",
    "Densidade Populacional",
    "PIB per Capita",
    "Código da Carta (peso fictício)"
};

typedef struct {
    char estado[30];
    char codigo[5];
    char nomeCidade[50];
    int populacao;
    float pib; 
    float area; 
    int numPontosTuristicos;
    float densidadePopulacional;
    float pibPerCapita;
} Carta;

void calcularAtributos(Carta *c) {
    c->densidadePopulacional = c->populacao / c->area;
    c->pibPerCapita = (c->pib * 1000000000) / c->populacao;
}

void mostrarCarta(Carta c) {
    printf("\n--- Carta: %s (%s) ---\n", c.nomeCidade, c.codigo);
    printf("Estado: %s\n", c.estado);
    printf("%s: %d\n", atributos[0], c.populacao);
    printf("%s: %.2f bilhões\n", atributos[1], c.pib);
    printf("%s: %.2f km²\n", atributos[2], c.area);
    printf("%s: %d\n", atributos[3], c.numPontosTuristicos);
    printf("%s: %.2f hab/km²\n", atributos[4], c.densidadePopulacional);
    printf("%s: %.2f\n", atributos[5], c.pibPerCapita);
    printf("%s: %d\n", atributos[6], atoi(c.codigo + 1));
}

int escolherAtributoJogador(Carta c) {
    int escolha;
    mostrarCarta(c);
    printf("\nEscolha um atributo (1-%d):\n", QTD_ATRIBUTOS);
    for (int i = 0; i < QTD_ATRIBUTOS; i++) {
        printf("%d) %s\n", i + 1, atributos[i]);
    }
    printf("Sua escolha: ");
    scanf("%d", &escolha);
    return escolha - 1;
}

float obterValorAtributo(Carta c, int atributo) {
    switch (atributo) {
        case 0: return c.populacao;
        case 1: return c.pib;
        case 2: return c.area;
        case 3: return c.numPontosTuristicos;
        case 4: return c.densidadePopulacional;
        case 5: return c.pibPerCapita;
        case 6: return atoi(c.codigo + 1);
        default: return 0;
    }
}

int main() {
    
    #ifdef _WIN32
        system("chcp 65001 > nul");
        setlocale(LC_ALL, ".UTF-8");
    #else
        setlocale(LC_ALL, "");
    #endif

    srand(time(NULL));

    Carta baralho[QTD_CARTAS] = {
        {"California", "E01", "Los Angeles", 3980400, 1040.0, 1302.0, 50, 0, 0},
        {"Sao Paulo", "B02", "São Paulo", 12300000, 530.0, 1521.0, 40, 0, 0},
        {"Ontario", "C03", "Toronto", 2730000, 400.0, 630.0, 35, 0, 0},
        {"Madrid", "E04", "Madrid", 3266000, 230.0, 604.0, 20, 0, 0}
    };

    for (int i = 0; i < QTD_CARTAS; i++) {
        calcularAtributos(&baralho[i]);
    }

    Carta jogador[QTD_CARTAS/2];
    Carta computador[QTD_CARTAS/2];
    for (int i = 0; i < QTD_CARTAS/2; i++) {
        jogador[i] = baralho[i];
        computador[i] = baralho[i + QTD_CARTAS/2];
    }

    for (int rodada = 0; rodada < QTD_CARTAS/2; rodada++) {
        printf("\n===== Rodada %d =====\n", rodada + 1);

        int atributoEscolhido = escolherAtributoJogador(jogador[rodada]);

        printf("\nCarta do computador:\n");
        mostrarCarta(computador[rodada]);

        float valorJogador = obterValorAtributo(jogador[rodada], atributoEscolhido);
        float valorComputador = obterValorAtributo(computador[rodada], atributoEscolhido);

        printf("\nResultado:\n");
        printf("Você: %.2f | Computador: %.2f\n", valorJogador, valorComputador);

        if (valorJogador > valorComputador) {
            printf("Você venceu a rodada!\n");
        } else if (valorJogador < valorComputador) {
            printf("Computador venceu a rodada!\n");
        } else {
            printf("Empate!\n");
        }
    }

    printf("\nFim do jogo!\n");
    return 0;
}