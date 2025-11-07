#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WIDTH 10
#define MAX_HEIGHT 20

typedef enum { VAZIO = 0, AZUL = 1, VERMELHO = 2 } Cell;

struct Campo {
    int largura;
    int altura;
    Cell grid[MAX_HEIGHT][MAX_WIDTH];
};

struct Missao {
    char texto[120];
};

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int lerIntSeguro() {
    int v;
    if (scanf("%d", &v) != 1) {
        limparBuffer();
        return -1;
    }
    limparBuffer();
    return v;
}

void iniciarCampo(struct Campo* campo, int altura, int largura) {
    campo->altura = altura;
    campo->largura = largura;
    for (int r = 0; r < altura; r++)
        for (int c = 0; c < largura; c++)
            campo->grid[r][c] = VAZIO;
}

void mostrarCampo(const struct Campo* campo) {
    printf("\nCampo (altura %d x largura %d):\n", campo->altura, campo->largura);
    for (int r = 0; r < campo->altura; r++) {
        printf("|");
        for (int c = 0; c < campo->largura; c++) {
            if (campo->grid[r][c] == VAZIO) printf(" .");
            else if (campo->grid[r][c] == AZUL) printf(" A");
            else if (campo->grid[r][c] == VERMELHO) printf(" R");
        }
        printf(" |\n");
    }
    printf(" ");
    for (int c = 0; c < campo->largura; c++) {
        if (c < 10) printf(" %d", c);
        else printf(" %c", 'A' + (c-10));
    }
    printf("\n");
}

typedef struct {
    int rotacoes;
    int forma[4][4][4];
} Tetromino;

Tetromino tetros[4];

void inicializarTetros() {
    Tetromino I = {2, {0}};
    int I0[4][4] = {
        {0,1,0,0},
        {0,1,0,0},
        {0,1,0,0},
        {0,1,0,0}
    };
    int I1[4][4] = {
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0}
    };
    memcpy(I.forma[0], I0, sizeof(I0));
    memcpy(I.forma[1], I1, sizeof(I1));

    Tetromino O = {1, {0}};
    int O0[4][4] = {
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    };
    memcpy(O.forma[0], O0, sizeof(O0));

    Tetromino T = {4, {0}};
    int T0[4][4] = {
        {0,0,0,0},
        {0,1,0,0},
        {1,1,1,0},
        {0,0,0,0}
    };
    int T1[4][4] = {
        {0,1,0,0},
        {0,1,1,0},
        {0,1,0,0},
        {0,0,0,0}
    };
    int T2[4][4] = {
        {0,0,0,0},
        {0,0,0,0},
        {1,1,1,0},
        {0,1,0,0}
    };
    int T3[4][4] = {
        {0,1,0,0},
        {1,1,0,0},
        {0,1,0,0},
        {0,0,0,0}
    };
    memcpy(T.forma[0], T0, sizeof(T0));
    memcpy(T.forma[1], T1, sizeof(T1));
    memcpy(T.forma[2], T2, sizeof(T2));
    memcpy(T.forma[3], T3, sizeof(T3));

    Tetromino L = {4, {0}};
    int L0[4][4] = {
        {0,0,0,0},
        {1,0,0,0},
        {1,1,1,0},
        {0,0,0,0}
    };
    int L1[4][4] = {
        {0,1,1,0},
        {0,1,0,0},
        {0,1,0,0},
        {0,0,0,0}
    };
    int L2[4][4] = {
        {0,0,0,0},
        {0,0,0,0},
        {1,1,1,0},
        {0,0,1,0}
    };
    int L3[4][4] = {
        {0,1,0,0},
        {0,1,0,0},
        {1,1,0,0},
        {0,0,0,0}
    };
    memcpy(L.forma[0], L0, sizeof(L0));
    memcpy(L.forma[1], L1, sizeof(L1));
    memcpy(L.forma[2], L2, sizeof(L2));
    memcpy(L.forma[3], L3, sizeof(L3));

    tetros[0] = I;
    tetros[1] = O;
    tetros[2] = T;
    tetros[3] = L;
}

int dropPiece(struct Campo* campo, int tetroIndex, int rot, int colStart, Cell cor, int* linhasCompletadas) {
    Tetromino* t = &tetros[tetroIndex];
    if (rot < 0) rot = 0;
    rot %= t->rotacoes;

    if (colStart < -3 || colStart >= campo->largura) return -1;

    int finalRow = -1;
    for (int row = 0; row <= campo->altura; row++) {
        int colisao = 0;
        for (int r = 0; r < 4 && !colisao; r++) {
            for (int c = 0; c < 4; c++) {
                if (t->forma[rot][r][c]) {
                    int campoR = row + r;
                    int campoC = colStart + c;
                    if (campoC < 0 || campoC >= campo->largura) {
                        colisao = 1; break;
                    }
                    if (campoR >= campo->altura) {
                        colisao = 1; break;
                    }
                    if (campoR >= 0 && campo->grid[campoR][campoC] != VAZIO) {
                        colisao = 1; break;
                    }
                }
            }
        }
        if (colisao) {
            finalRow = row - 1;
            break;
        }
    }

    if (finalRow == -1) {
        finalRow = campo->altura - 4;
    }

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (t->forma[rot][r][c]) {
                int campoR = finalRow + r;
                if (campoR < 0) {
                    return -1;
                }
            }
        }
    }

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (t->forma[rot][r][c]) {
                int campoR = finalRow + r;
                int campoC = colStart + c;
                if (campoR >= 0 && campoR < campo->altura && campoC >= 0 && campoC < campo->largura) {
                    campo->grid[campoR][campoC] = cor;
                }
            }
        }
    }

    int linhas = 0;
    for (int r = 0; r < campo->altura; r++) {
        int completa = 1;
        for (int c = 0; c < campo->largura; c++) {
            if (campo->grid[r][c] == VAZIO) { completa = 0; break; }
        }
        if (completa) {
            for (int rr = r; rr > 0; rr--) {
                for (int cc = 0; cc < campo->largura; cc++)
                    campo->grid[rr][cc] = campo->grid[rr-1][cc];
            }
            for (int cc = 0; cc < campo->largura; cc++) campo->grid[0][cc] = VAZIO;
            linhas++;
            r--;
        }
    }

    *linhasCompletadas = linhas;
    return 0;
}

void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    int sorteio = rand() % totalMissoes;
    strcpy(destino, missoes[sorteio]);
}

int verificarMissao(const char* missao, int linhasTotais, const struct Campo* campo, Cell corJogador) {
    if (strcmp(missao, "Completar 2 linhas") == 0) {
        return linhasTotais >= 2;
    }
    if (strncmp(missao, "Alcançar altura ", 16) == 0) {
        int alvo = atoi(missao + 16);
        for (int r = 0; r < campo->altura; r++) {
            for (int c = 0; c < campo->largura; c++) {
                if (campo->grid[r][c] == corJogador) {
                    int alturaAtual = campo->altura - r;
                    if (campo->altura - r >= alvo) return 1;
                }
            }
        }
        return 0;
    }
    if (strcmp(missao, "Limpar 2 linhas de uma vez") == 0) {
        return 0;
    }
    return 0;
}

int main() {
    srand((unsigned)time(NULL));
    inicializarTetros();

    int largura = 10, altura = 20;
    printf("Bem-vindo ao DESAFIO TETRIS STACK!\n");
    printf("Informe largura do campo (max %d, recomendado 10): ", MAX_WIDTH);
    int in = lerIntSeguro();
    if (in > 0 && in <= MAX_WIDTH) largura = in;
    printf("Informe altura do campo (max %d, recomendado 20): ", MAX_HEIGHT);
    in = lerIntSeguro();
    if (in > 0 && in <= MAX_HEIGHT) altura = in;

    struct Campo campo;
    iniciarCampo(&campo, altura, largura);

    char* missoesDisponiveis[] = {
        "Completar 2 linhas",
        "Alcançar altura 6",
        "Limpar 2 linhas de uma vez",
        "Alcançar altura 8"
    };
    int totalMissoes = 4;

    int numJogadores = 2;
    char missoesJogadores[2][120];
    int linhasPorJogador[2] = {0,0};
    int pontosPorJogador[2] = {0,0};
    Cell cores[2] = {AZUL, VERMELHO};

    for (int j = 0; j < numJogadores; j++) {
        atribuirMissao(missoesJogadores[j], missoesDisponiveis, totalMissoes);
        printf("Jogador %d - Missao: %s\n", j+1, missoesJogadores[j]);
    }

    int opcao = -1;
    int vencedor = -1;
    int turno = 0;

    do {
        printf("\n===== TETRIS STACK - Menu =====\n");
        printf("1 - Mostrar campo\n");
        printf("2 - Dropar peça (turno do jogador %d)\n", (turno%2)+1);
        printf("3 - Mostrar estatísticas\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        opcao = lerIntSeguro();

        switch (opcao) {
            case 1:
                mostrarCampo(&campo);
                break;

            case 2: {
                mostrarCampo(&campo);
                int player = turno % 2;
                printf("\nJogador %d (A cor %s) - escolha a peça:\n", player+1, (player==0?"AZUL":"VERMELHO"));
                printf("0 - I | 1 - O | 2 - T | 3 - L\n");
                printf("Indice da peça: ");
                int idx = lerIntSeguro();
                if (idx < 0 || idx > 3) {
                    printf("Peça inválida.\n");
                    break;
                }
                Tetromino* t = &tetros[idx];

                printf("Rotação (0 a %d): ", t->rotacoes-1);
                int rot = lerIntSeguro();
                if (rot < 0) rot = 0;
                rot %= t->rotacoes;

                printf("Coluna de início (ponto mais à esquerda da matriz 4x4) (pode usar negativos para alinhar): ");
                int col = lerIntSeguro();

                int linhasLimpadasPorDrop = 0;
                int res = dropPiece(&campo, idx, rot, col, cores[player], &linhasLimpadasPorDrop);
                if (res == -1) {
                    printf("\n🚨 A peça não coube: jogador %d sofreu um bloqueio no topo!\n", player+1);
                } else {
                    if (linhasLimpadasPorDrop > 0) {
                        printf("\n🎉 Jogador %d limpou %d linha(s) nesse drop!\n", player+1, linhasLimpadasPorDrop);
                        linhasPorJogador[player] += linhasLimpadasPorDrop;
                        pontosPorJogador[player] += linhasLimpadasPorDrop * 100;
                    } else {
                        printf("\nDrop realizado sem limpar linhas.\n");
                    }
                    if (linhasLimpadasPorDrop >= 2) {
                        pontosPorJogador[player] += 50 * linhasLimpadasPorDrop;
                    }
                }

                if (strcmp(missoesJogadores[player], "Limpar 2 linhas de uma vez") == 0 &&
                    linhasLimpadasPorDrop >= 2) {
                    vencedor = player;
                }

                for (int j = 0; j < numJogadores; j++) {
                    if (verificarMissao(missoesJogadores[j], linhasPorJogador[j], &campo, cores[j])) {
                        vencedor = j;
                    }
                }

                turno++;
                break;
            }

            case 3:
                printf("\n--- Estatísticas ---\n");
                for (int j = 0; j < numJogadores; j++) {
                    printf("Jogador %d - Missao: %s | Linhas completadas: %d | Pontos: %d\n",
                           j+1, missoesJogadores[j], linhasPorJogador[j], pontosPorJogador[j]);
                }
                mostrarCampo(&campo);
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

        if (vencedor != -1) {
            printf("\n🏆 Jogador %d venceu cumprindo a missao: %s\n", vencedor+1, missoesJogadores[vencedor]);
            mostrarCampo(&campo);
            break;
        }

    } while (opcao != 0);

    return 0;
}
