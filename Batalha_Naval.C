#include <stdio.h>

#define TAMANHO_TABULEIRO 10
#define TAMANHO_NAVIO 3
#define TAMANHO_HABILIDADE 5

#define AGUA 0
#define NAVIO 3
#define HABILIDADE 5

// =============================================================
// Função: inicializa o tabuleiro com água (0)
// =============================================================
void inicializarTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = AGUA;
        }
    }
}

// =============================================================
// Função: posiciona dois navios fixos (um horizontal e um vertical)
// =============================================================
void posicionarNavios(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    int linha_h = 2, coluna_h = 3;
    int linha_v = 5, coluna_v = 7;

    // Navio horizontal
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha_h][coluna_h + i] = NAVIO;
    }

    // Navio vertical
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha_v + i][coluna_v] = NAVIO;
    }
}

// =============================================================
// Função: cria matriz de habilidade tipo Cone (em forma triangular)
// =============================================================
void criarCone(int cone[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
            if (i <= TAMANHO_HABILIDADE / 2 && 
                j >= (TAMANHO_HABILIDADE / 2 - i) && 
                j <= (TAMANHO_HABILIDADE / 2 + i)) {
                cone[i][j] = 1;
            } else {
                cone[i][j] = 0;
            }
        }
    }
}

// =============================================================
// Função: cria matriz de habilidade tipo Cruz
// =============================================================
void criarCruz(int cruz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
            if (i == TAMANHO_HABILIDADE / 2 || j == TAMANHO_HABILIDADE / 2) {
                cruz[i][j] = 1;
            } else {
                cruz[i][j] = 0;
            }
        }
    }
}

// =============================================================
// Função: cria matriz de habilidade tipo Octaedro (losango)
// =============================================================
void criarOctaedro(int octaedro[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    int meio = TAMANHO_HABILIDADE / 2;

    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
            // Parte superior
            if (i <= meio && j >= meio - i && j <= meio + i) {
                octaedro[i][j] = 1;
            }
            // Parte inferior
            else if (i > meio && j >= i - meio && j < TAMANHO_HABILIDADE - (i - meio)) {
                octaedro[i][j] = 1;
            }
            else {
                octaedro[i][j] = 0;
            }
        }
    }
}

// =============================================================
// Função: aplica uma habilidade no tabuleiro
// =============================================================
void aplicarHabilidade(
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO],
    int habilidade[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE],
    int origemLinha, int origemColuna) {

    int metade = TAMANHO_HABILIDADE / 2;

    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {

            int linhaTabuleiro = origemLinha - metade + i;
            int colunaTabuleiro = origemColuna - metade + j;

            // Garante que não sai do tabuleiro
            if (linhaTabuleiro >= 0 && linhaTabuleiro < TAMANHO_TABULEIRO &&
                colunaTabuleiro >= 0 && colunaTabuleiro < TAMANHO_TABULEIRO) {

                // Se a posição da habilidade é 1 e não há navio, marca com 5
                if (habilidade[i][j] == 1 && tabuleiro[linhaTabuleiro][colunaTabuleiro] == AGUA) {
                    tabuleiro[linhaTabuleiro][colunaTabuleiro] = HABILIDADE;
                }
            }
        }
    }
}

// =============================================================
// Função: exibe o tabuleiro
// =============================================================
void exibirTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    printf("\n=== TABULEIRO COM HABILIDADES ===\n\n");

    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            if (tabuleiro[i][j] == AGUA)
                printf("~ ");  // Água
            else if (tabuleiro[i][j] == NAVIO)
                printf("# ");  // Navio
            else if (tabuleiro[i][j] == HABILIDADE)
                printf("* ");  // Área afetada
        }
        printf("\n");
    }

    printf("\nLegenda: ~ = Água | # = Navio | * = Área de Habilidade\n");
}

// =============================================================
// Função principal
// =============================================================
int main() {
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    int cone[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    int cruz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    int octaedro[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];

    // Inicializa o tabuleiro
    inicializarTabuleiro(tabuleiro);

    // Posiciona os navios
    posicionarNavios(tabuleiro);

    // Cria as habilidades
    criarCone(cone);
    criarCruz(cruz);
    criarOctaedro(octaedro);

    // Define posições no tabuleiro (fixas)
    int origemConeLinha = 3, origemConeColuna = 3;
    int origemCruzLinha = 6, origemCruzColuna = 2;
    int origemOctaedroLinha = 7, origemOctaedroColuna = 6;

    // Aplica habilidades
    aplicarHabilidade(tabuleiro, cone, origemConeLinha, origemConeColuna);
    aplicarHabilidade(tabuleiro, cruz, origemCruzLinha, origemCruzColuna);
    aplicarHabilidade(tabuleiro, octaedro, origemOctaedroLinha, origemOctaedroColuna);

    // Exibe o resultado final
    exibirTabuleiro(tabuleiro);

    return 0;
}
