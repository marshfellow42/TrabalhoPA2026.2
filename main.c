#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Item {
    char nome[100];
    char descricao[100];
    char tipo[100];
};

struct Jogador {
    char nome[100];
    int pontos_de_vida;
    int pontuacao;
    int posicao;
    struct Item itens[3];
    int rodadas_bloqueadas;
};

struct Casa {
    char simbolo[100];
    char descricao[100];
    char tipo[100];
};

struct RegistroRanking {
    char nome_vencedor[100];
    int pontuacao_vencedor;
    char nome_perdedor[100];
    int pontuacao_perdedor;
    int num_rodadas;
};

struct Partida {
    struct Jogador jogadores[2];
    int qtd_casas;
    int total_rodadas;
    int max_rodadas;
    struct RegistroRanking ranking;
};

void limpar_tela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void desenhar_tabuleiro(struct Partida *partida, char tabuleiro[][10]) {
    int p1 = (*partida).jogadores[0].posicao;
    int p2 = (*partida).jogadores[1].posicao;

    for (int i = 0; i < (*partida).qtd_casas; i++) {
        if (i == p1 && i == p2) {
            printf("[P1, P2] ");
        } else if (i == p1) {
            printf("P1 ");
        } else if (i == p2) {
            printf("P2 ");
        } else {
            printf("%s ", tabuleiro[i]);
        }
    }
    printf("\n");
    printf("%s: %d\n", (*partida).jogadores[0].nome, (*partida).jogadores[0].pontos_de_vida);
    printf("%s: %d\n", (*partida).jogadores[1].nome, (*partida).jogadores[1].pontos_de_vida);
    printf("\n");
    printf("%s: %d pontos\n", (*partida).jogadores[0].nome, (*partida).jogadores[0].pontuacao);
    printf("%s: %d pontos\n", (*partida).jogadores[1].nome, (*partida).jogadores[1].pontuacao);
    printf("\n");
    printf("%s: %d rodadas bloqueadas\n", (*partida).jogadores[0].nome, (*partida).jogadores[0].rodadas_bloqueadas);
    printf("%s: %d rodadas bloqueadas\n", (*partida).jogadores[1].nome, (*partida).jogadores[1].rodadas_bloqueadas);
    printf("\n");
}

void mover(struct Partida *partida, int jogador_atual, char tabuleiro[][10]) {
    struct Jogador *j = &(*partida).jogadores[jogador_atual];

    int dado = rand() % 6 + 1; // Um dado de 6 lados que nem Mario Party define onde o jogador vai cair.
    (*j).posicao += dado;

    // Não deixar passar da última casa
    if ((*j).posicao >= (*partida).qtd_casas) {
        (*j).posicao = (*partida).qtd_casas - 1;
    }

    // Se caiu numa casa especial, aplique o efeito aqui
    // e depois "consuma" a casa:
    if (strcmp(tabuleiro[(*j).posicao], "O") != 0) {
        if (strcmp(tabuleiro[(*j).posicao], "+") == 0) {
            (*j).pontuacao += rand_range(10, 30);
        } else if (strcmp(tabuleiro[(*j).posicao], "-") == 0) {
            (*j).pontuacao -= rand_range(10, 25);
            if ((*j).pontuacao < 0) {
                (*j).pontuacao = 0;
            }
        } else if (strcmp(tabuleiro[(*j).posicao], "H") == 0) {
            (*j).pontos_de_vida += rand_range(10, 20);
            if ((*j).pontos_de_vida > 100) {
                (*j).pontos_de_vida = 100;
            }
        } else if (strcmp(tabuleiro[(*j).posicao], "X") == 0) {
            (*j).pontos_de_vida -= rand_range(15, 30);
            if ((*j).pontos_de_vida < 0) {
                (*j).pontos_de_vida = 0;
            }
        } else if (strcmp(tabuleiro[(*j).posicao], "T") == 0) {
            (*j).posicao = rand_range(0, (*partida).qtd_casas - 1);
        } else if (strcmp(tabuleiro[(*j).posicao], "B") == 0) {
            (*j).rodadas_bloqueadas++;
        }
        strcpy(tabuleiro[(*j).posicao], "O");
    }
}

void jogar(struct Partida *partida, char tabuleiro[][10], int jogador_atual) {
    int fim = 0;
    while (!fim) {
        if ((*partida).total_rodadas >= (*partida).max_rodadas) {
            int vencedor = 0;
            printf("O número máximo de rodadas foi atingido!\n");

            if ((*partida).jogadores[0].pontuacao > (*partida).jogadores[1].pontuacao) {
                vencedor = 0;
            } else if ((*partida).jogadores[1].pontuacao > (*partida).jogadores[0].pontuacao) {
                vencedor = 1;
            } else if ((*partida).jogadores[0].pontuacao == (*partida).jogadores[1].pontuacao) {
                if ((*partida).jogadores[0].pontos_de_vida > (*partida).jogadores[1].pontos_de_vida) {
                    vencedor = 0;
                } else if ((*partida).jogadores[1].pontos_de_vida > (*partida).jogadores[0].pontos_de_vida) {
                    vencedor = 1;
                }
            }

            strcpy((*partida).ranking.nome_vencedor, (*partida).jogadores[vencedor].nome);
            (*partida).ranking.pontuacao_vencedor = (*partida).jogadores[vencedor].pontuacao;
            strcpy((*partida).ranking.nome_perdedor, (*partida).jogadores[1 - vencedor].nome);
            (*partida).ranking.pontuacao_perdedor = (*partida).jogadores[1 - vencedor].pontuacao;
            (*partida).ranking.num_rodadas = (*partida).total_rodadas;

            printf("%s venceu!\n", (*partida).ranking.nome_vencedor);

            FILE *arq;

            arq = fopen("ranking.txt", "a");

            time_t agora = time(NULL);
            struct tm *info = localtime(&agora);

            char data[16];
            char hora[16];

            strftime(data, sizeof(data), "%d-%m-%Y", info);
            strftime(hora, sizeof(hora), "%H:%M:%S", info);

            fprintf(arq, "%s\n%s\n", data, hora);
            fprintf(arq, "%s\n%d\n", (*partida).ranking.nome_vencedor, (*partida).ranking.pontuacao_vencedor);
            fprintf(arq, "%s\n%d\n", (*partida).ranking.nome_perdedor, (*partida).ranking.pontuacao_perdedor);
            fprintf(arq, "%d\n\n", (*partida).ranking.num_rodadas);

            fclose(arq);

            fim = 1;
            continue;
        } else if ((*partida).jogadores[jogador_atual].pontos_de_vida == 0) {
            printf("%s ficou sem vida!\n", (*partida).jogadores[jogador_atual].nome);

            jogador_atual = 1 - jogador_atual;

            printf("%s venceu!\n", (*partida).jogadores[jogador_atual].nome);

            strcpy((*partida).ranking.nome_vencedor, (*partida).jogadores[jogador_atual].nome);
            (*partida).ranking.pontuacao_vencedor = (*partida).jogadores[jogador_atual].pontuacao;
            strcpy((*partida).ranking.nome_perdedor, (*partida).jogadores[1 - jogador_atual].nome);
            (*partida).ranking.pontuacao_perdedor = (*partida).jogadores[1 - jogador_atual].pontuacao;
            (*partida).ranking.num_rodadas = (*partida).total_rodadas;

            FILE *arq;

            arq = fopen("ranking.txt", "a");

            time_t agora = time(NULL);
            struct tm *info = localtime(&agora);

            char data[16];
            char hora[16];

            strftime(data, sizeof(data), "%d-%m-%Y", info);
            strftime(hora, sizeof(hora), "%H:%M:%S", info);

            fprintf(arq, "%s\n%s\n", data, hora);
            fprintf(arq, "%s\n%d\n", (*partida).ranking.nome_vencedor, (*partida).ranking.pontuacao_vencedor);
            fprintf(arq, "%s\n%d\n", (*partida).ranking.nome_perdedor, (*partida).ranking.pontuacao_perdedor);
            fprintf(arq, "%d\n\n", (*partida).ranking.num_rodadas);

            fclose(arq);

            fim = 1;
            continue;
        }

        int escolha_tabuleiro = 0;
        if ((*partida).jogadores[jogador_atual].rodadas_bloqueadas > 0) {
            (*partida).jogadores[jogador_atual].rodadas_bloqueadas--;
            printf("%s está bloqueado.\n", (*partida).jogadores[jogador_atual].nome);
            (*partida).total_rodadas++;
            jogador_atual = 1 - jogador_atual;
        }

        printf("%s, você escolhe Mover casa (1) ou salvar e sair (0): ", (*partida).jogadores[jogador_atual].nome);
        scanf("%d", &escolha_tabuleiro);

        if (escolha_tabuleiro == 1) {
            mover(partida, jogador_atual, tabuleiro);
            limpar_tela();
            desenhar_tabuleiro(partida, tabuleiro);

            (*partida).total_rodadas++;

            if ((*partida).jogadores[jogador_atual].posicao == (*partida).qtd_casas - 1) {
                strcpy((*partida).ranking.nome_vencedor, (*partida).jogadores[jogador_atual].nome);
                (*partida).ranking.pontuacao_vencedor = (*partida).jogadores[jogador_atual].pontuacao;
                strcpy((*partida).ranking.nome_perdedor, (*partida).jogadores[1 - jogador_atual].nome);
                (*partida).ranking.pontuacao_perdedor = (*partida).jogadores[1 - jogador_atual].pontuacao;
                (*partida).ranking.num_rodadas = (*partida).total_rodadas;

                printf("%s venceu!\n", (*partida).ranking.nome_vencedor);
                printf("Chegou na linha de chegada.\n");
                printf("Total de rodadas: %d.\n", (*partida).ranking.num_rodadas);

                FILE *arq;

                arq = fopen("ranking.txt", "a");

                time_t agora = time(NULL);
                struct tm *info = localtime(&agora);

                char data[16];
                char hora[16];

                strftime(data, sizeof(data), "%d-%m-%Y", info);
                strftime(hora, sizeof(hora), "%H:%M:%S", info);

                fprintf(arq, "%s\n%s\n", data, hora);
                fprintf(arq, "%s\n%d\n", (*partida).ranking.nome_vencedor, (*partida).ranking.pontuacao_vencedor);
                fprintf(arq, "%s\n%d\n", (*partida).ranking.nome_perdedor, (*partida).ranking.pontuacao_perdedor);
                fprintf(arq, "%d\n\n", (*partida).ranking.num_rodadas);

                fclose(arq);
                fim = 1;
            }

            jogador_atual = 1 - jogador_atual; // alterna entre 0 e 1
        } else if (escolha_tabuleiro == 0) {
            FILE *arq;

            arq = fopen("save.txt", "w");

            fprintf(arq, "%s\n%d\n%d\n%d\n%d\n\n", (*partida).jogadores[0].nome, (*partida).jogadores[0].pontos_de_vida, (*partida).jogadores[0].pontuacao, (*partida).jogadores[0].posicao, (*partida).jogadores[0].rodadas_bloqueadas);
            fprintf(arq, "%s\n%d\n%d\n%d\n%d\n\n", (*partida).jogadores[1].nome, (*partida).jogadores[1].pontos_de_vida, (*partida).jogadores[1].pontuacao, (*partida).jogadores[1].posicao, (*partida).jogadores[1].rodadas_bloqueadas);
            fprintf(arq, "%d\n%d\n%d\n%d\n\n", (*partida).qtd_casas, (*partida).total_rodadas, (*partida).max_rodadas, jogador_atual);

            for (int i = 0; i < (*partida).qtd_casas; i++) {
                fprintf(arq, "%s\n", tabuleiro[i]);
            }

            fclose(arq);
            fim = 1;
        }
    }
}

void inicio(struct Partida *partida, struct Casa *casas, int qtd_casas_especiais) {
    // Inicializar as informações dos jogadores
    printf("Digite o nome do Jogador 1: ");
    scanf("%99s", (*partida).jogadores[0].nome);
    printf("Digite o nome do Jogador 2: ");
    scanf("%99s", (*partida).jogadores[1].nome);

    (*partida).jogadores[0].pontos_de_vida = 100;
    (*partida).jogadores[1].pontos_de_vida = 100;

    (*partida).jogadores[0].pontuacao = 0;
    (*partida).jogadores[1].pontuacao = 0;

    (*partida).jogadores[0].posicao = 0;
    (*partida).jogadores[1].posicao = 0;

    (*partida).jogadores[0].rodadas_bloqueadas = 0;
    (*partida).jogadores[1].rodadas_bloqueadas = 0;

    printf("\n");

    // Gerar o tabuleiro
    (*partida).qtd_casas = 30;
    char tabuleiro[(*partida).qtd_casas][10]; 

    for (int i = 0; i < (*partida).qtd_casas; i++) {
        int dado = rand() % qtd_casas_especiais;
        tabuleiro[i][0] = casas[dado].simbolo[0];
        tabuleiro[i][1] = '\0';
    }
    
    strcpy(tabuleiro[0], "O"); // A primeira casa sempre será vazia

    desenhar_tabuleiro(partida, tabuleiro);

    (*partida).total_rodadas = 0;
    (*partida).max_rodadas = 20;

    jogar(partida, tabuleiro, 0);
}

void continuar(struct Partida *partida) {
    FILE *arq = fopen("save.txt", "r");

    if (arq == NULL) {
        printf("O save não existe.\n");
        return;
    }

    char linha[1024];

    char tabuleiro[30][10];
    int jogador_atual = 0;
    int campo = 0;

    while (fgets(linha, sizeof linha, arq)) {
        linha[strcspn(linha, "\n")] = '\0';

        switch (campo) {
            case 0:
                strcpy((*partida).jogadores[0].nome, linha);
                break;
            case 1:
                (*partida).jogadores[0].pontos_de_vida = atoi(linha);
                break;
            case 2:
                (*partida).jogadores[0].pontuacao = atoi(linha);
                break;
            case 3:
                (*partida).jogadores[0].posicao = atoi(linha);
                break;
            case 4:
                (*partida).jogadores[0].rodadas_bloqueadas = atoi(linha);
                break;
            case 6:
                strcpy((*partida).jogadores[1].nome, linha);
                break;
            case 7:
                (*partida).jogadores[1].pontos_de_vida = atoi(linha);
                break;
            case 8:
                (*partida).jogadores[1].pontuacao = atoi(linha);
                break;
            case 9:
                (*partida).jogadores[1].posicao = atoi(linha);
                break;
            case 10:
                (*partida).jogadores[1].rodadas_bloqueadas = atoi(linha);
                break;
            case 12:
                (*partida).qtd_casas = atoi(linha);
                break;
            case 13:
                (*partida).total_rodadas = atoi(linha);
                break;
            case 14:
                (*partida).max_rodadas = atoi(linha);
                break;
            case 15:
                jogador_atual = atoi(linha);
                break;
            case 16:
                if ((*partida).qtd_casas <= 0) {
                    printf("Save corrompido.\n");
                    fclose(arq);
                    return;
                }

                for (int i = 0; i < (*partida).qtd_casas; i++) {
                    if (fgets(linha, sizeof linha, arq) == NULL) {
                        printf("Save corrompido (tabuleiro incompleto).\n");
                        fclose(arq);
                        return;
                    }
                    linha[strcspn(linha, "\n")] = '\0';
                    strcpy(tabuleiro[i], linha);
                }
                break;
        }

        campo++;
    }

    fclose(arq);

    limpar_tela();
    desenhar_tabuleiro(partida, tabuleiro);

    jogar(partida, tabuleiro, jogador_atual);
}

// --------------------------------------------------------------------------------------------------------------------------------------------------

int main() {
    srand(time(NULL)); 

    const int total_casas_especiais = 6;

    struct Partida partida;
    // Inicializar a struct para evitar que o lixo na memória cause bugs na hora de ler os símbolos.
    struct Casa casas[total_casas_especiais];
    memset(casas, 0, sizeof(casas));

    FILE *arq_casas;
    
    arq_casas = fopen("casas.txt", "r");
    
    if (arq_casas == NULL) {
        printf("O arquivo casas.txt não foi aberto.");
        return 1;
    };

    char linha[1024];
    int casa_atual = 0;
    // Ler todas as casas especiais no arquivo casas.txt ao invés de colocar as casas especiais direto no código.
    while (fgets(linha, sizeof linha, arq_casas)) {
        if (casas[casa_atual].simbolo[0] == '\0') {
            strcpy(casas[casa_atual].simbolo, linha);
        } else if (casas[casa_atual].descricao[0] == '\0') {
            strcpy(casas[casa_atual].descricao, linha);
        } else if (casas[casa_atual].tipo[0] == '\0') {
            strcpy(casas[casa_atual].tipo, linha);
        } else {
            casa_atual++;
        }
    }

    fclose(arq_casas);

    int escolha = 0;

    printf("1) Nova Partida\n"
            "2) Continuar Partida Salva\n"
            "3) Ver Ranking\n"
            "4) Instruções\n"
            "0) Sair\n");
    
    scanf("%d", &escolha);
    
    switch (escolha) {
        case 1:
            limpar_tela();
            inicio(&partida, casas, total_casas_especiais);
            break;
        case 2:
            continuar(&partida);
            break;
        case 3: {
            FILE *arq = fopen("ranking.txt", "r");

            if (arq == NULL) {
                printf("O arquivo de ranking não existe.\n");
                return 1;
            }

            char linha[1024];

            int total_linhas = 0;

            while (fgets(linha, sizeof linha, arq)) {
                total_linhas++;
            }
            rewind(arq);

            if (total_linhas == 0) {
                printf("O ranking está vazio.\n");
                fclose(arq);
                return 0;
            }

            char datas[total_linhas][16];
            char horas[total_linhas][16];
            char vencedores[total_linhas][1024];
            int  pontos_vencedores[total_linhas];
            char perdedores[total_linhas][1024];
            int  pontos_perdedores[total_linhas];

            int casa_atual = 0;
            int campo = 0;

            while (fgets(linha, sizeof linha, arq)) {
                linha[strcspn(linha, "\n")] = '\0';

                if (campo == 0) {
                    strcpy(datas[casa_atual], linha);
                } else if (campo == 1) {
                    strcpy(horas[casa_atual], linha);
                } else if (campo == 2) {
                    strcpy(vencedores[casa_atual], linha);
                } else if (campo == 3) {
                    pontos_vencedores[casa_atual] = atoi(linha);
                } else if (campo == 4) {
                    strcpy(perdedores[casa_atual], linha);
                } else if (campo == 5) {
                    pontos_perdedores[casa_atual] = atoi(linha);
                } else if (campo == 6) {
                    casa_atual++;
                }

                campo++;

                if (campo == 8) {
                    campo = 0;
                }
            }

            fclose(arq);

            // Bubble Sort para ordenação
            // Ordena os pontos e o nome dos vencedores na mesma ordem
            for (int i = 0; i < casa_atual - 1; i++) {
                for (int j = 0; j < casa_atual - 1 - i; j++) {
                    if (pontos_vencedores[j] < pontos_vencedores[j + 1]) {
                        int tmp_p = pontos_vencedores[j];
                        pontos_vencedores[j] = pontos_vencedores[j + 1];
                        pontos_vencedores[j + 1] = tmp_p;

                        char tmp_n[1024];
                        strcpy(tmp_n, vencedores[j]);
                        strcpy(vencedores[j], vencedores[j + 1]);
                        strcpy(vencedores[j + 1], tmp_n);
                    }
                }
            }

            // for (int i = 0; i < casa_atual - 1; i++) {
            //     for (int j = 0; j < casa_atual - 1 - i; j++) {
            //         if (pontos_perdedores[j] < pontos_perdedores[j + 1]) {
            //             int tmp_p = pontos_perdedores[j];
            //             pontos_perdedores[j] = pontos_perdedores[j + 1];
            //             pontos_perdedores[j + 1] = tmp_p;

            //             char tmp_n[1024];
            //             strcpy(tmp_n, perdedores[j]);
            //             strcpy(perdedores[j], perdedores[j + 1]);
            //             strcpy(perdedores[j + 1], tmp_n);
            //         }
            //     }
            // }

            for (int i = 0; i < casa_atual; i++) {
                printf("%d) %s - %d pontos\n", i + 1, vencedores[i], pontos_vencedores[i]);
            }
            // for (int i = 0; i < casa_atual; i++) {
            //     printf("%d) %s - %d pontos\n", i + 1, perdedores[i], pontos_perdedores[i]);
            // }
            break;
        }
        case 4:
            printf("%s", casas[1].simbolo);
            break;
        case 0:
            return 0;
            break;
        default:
            printf("Esta opção não existe.\n");
    }
}