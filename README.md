# Super Trunfo – Nível Avançado

Este projeto em C implementa um sistema de comparação entre duas cartas do jogo Super Trunfo, mantendo os recursos dos níveis básico e intermediário, e adicionando novos cálculos como Super Poder.

## Funcionalidades

- Leitura de duas cartas via entrada do usuário.
- População armazenada como **unsigned long int** (suporta cidades muito grandes).
- Cálculo de:
  - Densidade Populacional
  - PIB per Capita
  - Super Poder (população + área + PIB + pontos turísticos + PIB per capita + inverso da densidade)
- Comparação carta a carta.
  - Na densidade: **menor valor vence**
  - Nos demais atributos: **maior valor vence**
- Exibição do vencedor atributo por atributo.

## Compilação

### Linux / Mac
```bash
gcc super_trunfo.c -o super_trunfo
./super_trunfo
