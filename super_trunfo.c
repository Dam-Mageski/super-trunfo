#include <stdio.h>
#include <string.h>

#define MAX_STR 64

typedef struct {
    char estado[MAX_STR];
    char codigo[MAX_STR];
    char nome[MAX_STR];

    unsigned long int populacao;  // agora cabe números grandes
    double area;                  // km²
    double pib;                   // mantenha a mesma unidade em todas as cartas
    int pontos_turisticos;

    // derivados
    double densidade;     // hab/km²
    double pib_percapita; // pib / populacao
    float super_poder;    // soma pedida
} Carta;

static void lerCarta(Carta *c, int idx) {
    printf("=== Entrada da Carta %d ===\n", idx);
    printf("Estado: ");            fgets(c->estado, MAX_STR, stdin);
    printf("Codigo: ");            fgets(c->codigo, MAX_STR, stdin);
    printf("Nome: ");              fgets(c->nome,   MAX_STR, stdin);

    // remover '\n'
    c->estado[strcspn(c->estado, "\n")] = 0;
    c->codigo[strcspn(c->codigo, "\n")] = 0;
    c->nome[strcspn(c->nome, "\n")]     = 0;

    printf("Populacao (inteiro >= 0): ");
    scanf("%lu", &c->populacao);

    printf("Area (km2): ");
    scanf("%lf", &c->area);

    printf("PIB (mesma unidade para todas as cartas): ");
    scanf("%lf", &c->pib);

    printf("Pontos Turisticos (inteiro): ");
    scanf("%d", &c->pontos_turisticos);

    // consumir '\n' pendente do scanf
    getchar();
}

static void calcularDerivados(Carta *c) {
    if (c->area > 0.0) {
        c->densidade = (double)c->populacao / c->area;
    } else {
        c->densidade = 0.0; // área inválida => define 0 para não explodir
    }

    if (c->populacao > 0UL) {
        c->pib_percapita = c->pib / (double)c->populacao;
    } else {
        c->pib_percapita = 0.0;
    }

    double inv_densidade = (c->densidade > 0.0) ? (1.0 / c->densidade) : 0.0;

    // soma em double e converte para float no final (evita estouro de precisão)
    double soma = (double)c->populacao
                + c->area
                + c->pib
                + (double)c->pontos_turisticos
                + c->pib_percapita
                + inv_densidade;

    c->super_poder = (float)soma;
}

static void exibirCarta(const Carta *c, int idx) {
    printf("\n=== Carta %d ===\n", idx);
    printf("Estado: %s\n", c->estado);
    printf("Codigo: %s\n", c->codigo);
    printf("Nome: %s\n", c->nome);
    printf("Populacao: %lu\n", c->populacao);
    printf("Area: %.2f km2\n", c->area);
    printf("PIB: %.2f\n", c->pib);
    printf("Pontos Turisticos: %d\n", c->pontos_turisticos);
    printf("Densidade Populacional: %.6f hab/km2\n", c->densidade);
    printf("PIB per Capita: %.6f\n", c->pib_percapita);
    printf("Super Poder: %.6f\n", c->super_poder);
}

static void comparar(const Carta *c1, const Carta *c2) {
    printf("\nComparacao de Cartas:\n");

    // 1 = Carta 1 venceu, 0 = Carta 2 venceu
    int r;

    r = (c1->populacao > c2->populacao);
    printf("Populacao: Carta %s venceu (%d)\n", r ? "1" : "2", r);

    r = (c1->area > c2->area);
    printf("Area: Carta %s venceu (%d)\n", r ? "1" : "2", r);

    r = (c1->pib > c2->pib);
    printf("PIB: Carta %s venceu (%d)\n", r ? "1" : "2", r);

    r = (c1->pontos_turisticos > c2->pontos_turisticos);
    printf("Pontos Turisticos: Carta %s venceu (%d)\n", r ? "1" : "2", r);

    // densidade: MENOR vence
    r = (c1->densidade < c2->densidade);
    printf("Densidade Populacional: Carta %s venceu (%d)\n", r ? "1" : "2", r);

    r = (c1->pib_percapita > c2->pib_percapita);
    printf("PIB per Capita: Carta %s venceu (%d)\n", r ? "1" : "2", r);

    r = (c1->super_poder > c2->super_poder);
    printf("Super Poder: Carta %s venceu (%d)\n", r ? "1" : "2", r);
}

int main(void) {
    Carta c1 = {0}, c2 = {0};

    lerCarta(&c1, 1);
    lerCarta(&c2, 2);

    calcularDerivados(&c1);
    calcularDerivados(&c2);

    exibirCarta(&c1, 1);
    exibirCarta(&c2, 2);

    comparar(&c1, &c2);

    return 0;
} 
