#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LINHAS 10
#define COLUNAS 10

// Estrutura para representar o tabuleiro
typedef struct {
    int navios[LINHAS][COLUNAS];
    int tiros[LINHAS][COLUNAS];
} Tabuleiro;

// Função para inicializar o tabuleiro
void inicializaTabuleiro(Tabuleiro *tabuleiro) {
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            tabuleiro->navios[i][j] = 0;
            tabuleiro->tiros[i][j] = 0;
        }
    }
}

// Função para imprimir o tabuleiro
void imprimeTabuleiro(Tabuleiro *tabuleiro) {
    printf("  ");
    for (int i = 0; i < COLUNAS; i++) {
        printf("%d ", i);
    }
    printf("\n");
    for (int i = 0; i < LINHAS; i++) {
        printf("%d ", i);
        for (int j = 0; j < COLUNAS; j++) {
            if (tabuleiro->tiros[i][j] == 1) {
                if (tabuleiro->navios[i][j] == 1) {
                    printf("X ");
                } else {
                    printf("O ");
                }
            } else {
                printf("~ ");
            }
        }
        printf("\n");
    }
}

// Função para colocar navios aleatórios no tabuleiro
void colocaNavios(Tabuleiro *tabuleiro) {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        int linha = rand() % LINHAS;
        int coluna = rand() % COLUNAS;
        tabuleiro->navios[linha][coluna] = 1;
    }
}

// Função para verificar se um tiro acertou um navio
int verificaTiro(Tabuleiro *tabuleiro, int linha, int coluna) {
    if (tabuleiro->navios[linha][coluna] == 1) {
        return 1;
    } else {
        return 0;
    }
}

// Função para aplicar habilidades especiais
void aplicaHabilidade(Tabuleiro *tabuleiro, int linha, int coluna) {
    // Habilidade "Fogo Cerrado": destroi todos os navios em uma área de 3x3
    if (linha >= 1 && linha <= 8 && coluna >= 1 && coluna <= 8) {
        for (int i = linha - 1; i <= linha + 1; i++) {
            for (int j = coluna - 1; j <= coluna + 1; j++) {
                if (tabuleiro->navios[i][j] == 1) {
                    tabuleiro->navios[i][j] = 0;
                    printf("Navio destruído em (%d, %d)!\n", i, j);
                }
            }
        }
    }
}

int main() {
    Tabuleiro tabuleiro;
    inicializaTabuleiro(&tabuleiro);
    colocaNavios(&tabuleiro);

    while (1) {
        imprimeTabuleiro(&tabuleiro);
        printf("Digite a linha e a coluna do tiro (separados por espaço): "tiro (separados por espaço): ')'
        int linha, coluna;
        scanf("%d %d", &linha, &coluna);

        if (linha < 0 || linha >= LINHAS || coluna < 0 || coluna >= COLUNAS) {
            printf("Coordenadas inválidas!\n");
            continue;
        }

        if (tabuleiro.tiros[linha][coluna] == 1) {
            printf("Você já atirou aqui!\n");
            continue;
        }

        tabuleiro.tiros[linha][coluna] = 1;

        if (verificaTiro(&tabuleiro, linha, coluna)) {
            printf("Acertou um navio!\n");
            aplicaHabilidade(&tabuleiro, linha, coluna);
        } else {
            printf("Errou!\n");
        }
    }

    return 0;
}