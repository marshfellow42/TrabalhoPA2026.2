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

struct Partida {
    struct Jogador jogadores[2];
    int qtd_casas;
};

struct RegistroRanking {
    char nome[100];
};

void limpar_tela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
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

    printf("\n");

    // Gerar o tabuleiro
    (*partida).qtd_casas = 30;
    char tabuleiro[(*partida).qtd_casas][10]; // 30 casas, cada uma com até 9 caracteres + '\0'

    for (int i = 0; i < (*partida).qtd_casas; i++) {
        int dado = rand() % 20 + 1; // Um dado de 20 lados define se a casa atual vai ser uma casa especial ou não.
        if (dado < qtd_casas_especiais) {
            tabuleiro[i][0] = casas[dado].simbolo[0];
            tabuleiro[i][1] = '\0';
        } else {
            strcpy(tabuleiro[i], "O");
        }
    }

    strcpy(tabuleiro[0], "[P1, P2]");

    for (int i = 0; i < (*partida).qtd_casas; i++) {
        printf("%s ", tabuleiro[i]);
    }
    printf("\n");

    // Mover casa
    int escolha_tabuleiro = 0;
    printf("%s, você escolhe Mover casa (1) ou salvar (0): ", (*partida).jogadores[0].nome);
    scanf("%d", &escolha_tabuleiro);
    switch (escolha_tabuleiro) {
        case 1:
            int dado = rand() % 6 + 1; // Um dado de 6 lados que nem Mario Party define onde o jogador vai cair.
            (*partida).jogadores[0].posicao += dado;
            // Incluir aqui os efeitos de cada casa especial
            strcpy(tabuleiro[(*partida).jogadores[0].posicao], "P1");
            for (int i = 0; i < (*partida).qtd_casas; i++) {
                printf("%s ", tabuleiro[i]);
            }
            printf("\n");
            break;
        case 0:
            // Criar um arquivo novo chamado save.txt para salvar as informações dos jogadores e também salvar o tabuleiro inteiro
    }

    printf("%s, você escolhe Mover casa (1) ou salvar (0): ", (*partida).jogadores[1].nome);
    scanf("%d", &escolha_tabuleiro);
    switch (escolha_tabuleiro) {
        case 1:
            int dado = rand() % 6 + 1;
            (*partida).jogadores[1].posicao += dado;
            strcpy(tabuleiro[(*partida).jogadores[1].posicao], "P2");
            for (int i = 0; i < (*partida).qtd_casas; i++) {
                printf("%s ", tabuleiro[i]);
            }
            printf("\n");
            break;
        case 0:

    }

    // Se possível, uma forma de otimização desse código seria fazer a função de mover, uma função dedicada tipo void mover()
    // Pois facilitaria a reimplementação de mover sobre o tabuleiro ao redor do código em diversas instâncias.
    // Mas só otimizar após o jogo inteiro estar funcional com esse código espaguete
    // Pois não temos tempo para otimizar algo antes de ter um jogo funcional

    if ((*partida).jogadores[0].posicao == (*partida).jogadores[1].posicao) {
        strcpy(tabuleiro[(*partida).jogadores[0].posicao], "[P1, P2]");
    }

    // Esse sistema tem que melhorar
    // Primeiro, mudar o status do tabuleiro após o jogador mudar de casa
    // [P1, P2] tem que virar P2 após o P1 mover
    // E P2 tem que virar O quando a casa tiver vazia após P2 mover
    // Quando os efeitos da casa especial for usada no jogador, também transformar a casa em O
    for (int i = 0; i < (*partida).qtd_casas; i++) {
        printf("%s ", tabuleiro[i]);
    }
    printf("\n");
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
            break;
        case 3:
            break;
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