# Arena dos Algoritmos

## Equipe

- Leandro Cândido: Responsável pela criação do tabuleiro e de todos os sistemas essenciais.
- Pedro Bedê: Responsável por implementar o sistema de itens e o inventário
- Gabriella Lopes: Responsável por aplicar os efeitos das casas especiais
- Gabriel Carvalho: Responsável por criar o sistema de salvar o progresso do jogo.

## Regras do jogo

### Objetivo
Vencer a partida de duas formas possíveis: **chegar primeiro na última casa (casa 30)**, ou **deixar o adversário sem vida**. Se ninguém conseguir isso em 20 rodadas, vence quem tiver mais pontos.

### Preparação
- O jogo é para **2 jogadores**.
- O tabuleiro tem **30 casas**, e a primeira é sempre vazia (`O`).
- As demais casas são sorteadas entre os símbolos definidos em `casas.txt`.
- Cada jogador começa com **100 de vida**, **0 pontos** e na **posição inicial**.
- A partida tem limite de **20 rodadas**.

### Como jogar
1. Os jogadores se alternam, começando pelo Jogador 1.
2. Na sua vez, o jogador escolhe **Mover** ou **Salvar e sair**.
3. Ao mover, o jogo rola um **dado de 6 lados** e o peão avança essa quantidade de casas.
4. Se o resultado passar da última casa, o peão para na última casa.
5. Se os dois peões estiverem na mesma casa, o tabuleiro mostra `[P1, P2]`.
6. A cada movimento, o contador de rodadas aumenta em 1. Ele conta **cada jogada**, não um turno completo dos dois jogadores. Na prática, são 20 jogadas no total, ou 10 para cada um.

### Casas especiais
O efeito é aplicado na hora. Depois a casa é **consumida** e vira vazia (`O`), então só funciona uma vez.

| Símbolo | Efeito |
|---|---|
| `+` | Ganha de **10 a 30 pontos** |
| `-` | Perde de **10 a 25 pontos** (nunca fica abaixo de 0) |
| `H` | Recupera de **10 a 20 de vida** (máximo 100) |
| `X` | Perde de **15 a 30 de vida** (mínimo 0) |
| `T` | **Teletransporte** para uma casa aleatória do tabuleiro |
| `B` | **Bloqueio**: o jogador perde a próxima vez |
| `O` | Casa vazia, sem efeito |

## Fim da partida
A partida termina em uma destas situações, nesta ordem de verificação:

1. **Limite de rodadas:** ao atingir 20 rodadas, vence quem tiver **mais pontos**. Em caso de empate, vence quem tiver **mais vida**. Se ainda empatar, o Jogador 1 vence por padrão.
2. **Vida zerada:** se o jogador da vez estiver com 0 de vida, ele perde e o adversário vence.
3. **Linha de chegada:** quem chegar primeiro na casa 30 vence.

O resultado é gravado em `ranking.txt` com data, hora, vencedor, perdedor, pontuações e número de rodadas.

## Salvar e continuar
- Escolhendo **0** na sua vez, o jogo salva o estado completo em `save.txt` (jogadores, rodadas, de quem é a vez e o tabuleiro) e encerra.
- No menu, **Continuar Partida Salva (2)** carrega o `save.txt` e retoma de onde parou.

## Ranking
A opção **3** do menu lista os vencedores em ordem decrescente de pontuação.

## Diagrama das structs

```mermaid
classDiagram
    direction LR
    class Item {
        char nome[100]
        char descricao[100]
        char tipo[100]
    }

    class Jogador {
        char nome[100]
        int pontos_de_vida
        int pontuacao
        int posicao
        struct Item itens[3]
        int rodadas_bloqueadas
    }

    class Casa {
        char simbolo[100]
        char descricao[100]
        char tipo[100]
    }

    class RegistroRanking {
        char nome_vencedor[100];
        int pontuacao_vencedor;
        char nome_perdedor[100];
        int pontuacao_perdedor;
        int num_rodadas;
    }

    class Partida {
        struct Jogador jogadores[2];
        int qtd_casas;
        int total_rodadas;
        int max_rodadas;
        struct RegistroRanking ranking;
    }

    Item --> Jogador
    Jogador --> Partida
    RegistroRanking --> Partida
```

## Relacionamento entre os módulos

```mermaid
classDiagram
    direction LR
    class desenhar_tabuleiro {
        struct Partida *partida
        char tabuleiro[][10]
    }

    class mover {
        struct Partida *partida
        int jogador_atual
        char tabuleiro[][10]
    }

    class jogar {
        struct Partida *partida
        char tabuleiro[][10]
        int jogador_atual
    }

    class inicio {
        struct Partida *partida
        struct Casa *casas
        int qtd_casas_especiais
    }

    class continuar {
        struct Partida *partida
    }

    class main {
    }

    inicio --> main
    continuar --> main
    jogar --> inicio
    jogar --> continuar
    mover --> jogar
    desenhar_tabuleiro --> jogar

```

## Justificativa do algoritmo de ordenação utilizado no ranking

O Bubble Sort foi utilizado por ser um algorítimo de ordenação simples de implementar e que pudesse utilizar de forma decrescente.