#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5     // Tamanho fixo da fila
#define TAM_PILHA 3    // Capacidade máxima da pilha de reserva

// Struct que representa uma peça do Tetris
typedef struct {
    char nome;   // Tipo da peça: I, O, T, L
    int id;      // Identificador único
} Peca;

// Estrutura da fila circular
typedef struct {
    Peca fila[TAM_FILA];
    int inicio;
    int fim;
    int quantidade;
} FilaPecas;

// Estrutura da pilha linear
typedef struct {
    Peca pilha[TAM_PILHA];
    int topo;
} PilhaReserva;

// Função que gera uma peça automaticamente
Peca gerarPeca(int id) {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = id;
    return nova;
}

// Inicializa a fila com peças aleatórias
void inicializarFila(FilaPecas* f) {
    f->inicio = 0;
    f->fim = 0;
    f->quantidade = 0;

    for (int i = 0; i < TAM_FILA; i++) {
        f->fila[f->fim] = gerarPeca(i);
        f->fim = (f->fim + 1) % TAM_FILA;
        f->quantidade++;
    }
}

// Inicializa a pilha de reserva
void inicializarPilha(PilhaReserva* p) {
    p->topo = -1;
}

// Insere nova peça no final da fila (mantém sempre cheia)
void inserirNovaPecaFila(FilaPecas* f, int* contadorID) {
    f->fila[f->fim] = gerarPeca((*contadorID)++);
    f->fim = (f->fim + 1) % TAM_FILA;
    f->quantidade++;
}

// Remove peça do início da fila (dequeue)
Peca removerFila(FilaPecas* f) {
    Peca removida = f->fila[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->quantidade--;
    return removida;
}

// Empilha peça na pilha de reserva
void push(PilhaReserva* p, Peca x) {
    if (p->topo == TAM_PILHA - 1) {
        printf("\nA pilha de reserva está cheia! Não é possível reservar.\n");
        return;
    }
    p->pilha[++p->topo] = x;
    printf("\nPeça [%c %d] reservada com sucesso!\n", x.nome, x.id);
}

// Desempilha peça da pilha de reserva
void pop(PilhaReserva* p) {
    if (p->topo == -1) {
        printf("\nA pilha de reserva está vazia! Não há peça para usar.\n");
        return;
    }
    Peca usada = p->pilha[p->topo--];
    printf("\nPeça usada da reserva: [%c %d]\n", usada.nome, usada.id);
}

// Exibe o estado atual da fila e da pilha
void exibirEstado(FilaPecas* f, PilhaReserva* p) {
    printf("\n--- Estado atual ---\n");

    // Exibe fila
    printf("Fila de peças:\t");
    int idx = f->inicio;
    for (int i = 0; i < f->quantidade; i++) {
        printf("[%c %d] ", f->fila[idx].nome, f->fila[idx].id);
        idx = (idx + 1) % TAM_FILA;
    }
    printf("\n");

    // Exibe pilha
    printf("Pilha de reserva (Topo -> Base):\t");
    if (p->topo == -1) {
        printf("(vazia)");
    } else {
        for (int i = p->topo; i >= 0; i--) {
            printf("[%c %d] ", p->pilha[i].nome, p->pilha[i].id);
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    FilaPecas fila;
    PilhaReserva pilha;
    int contadorID = TAM_FILA;  // IDs começam após os iniciais
    int opcao;

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    do {
        exibirEstado(&fila, &pilha);

        printf("\nOpções:\n");
        printf("1 - Jogar peça (dequeue)\n");
        printf("2 - Reservar peça (push)\n");
        printf("3 - Usar peça reservada (pop)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: {
                if (fila.quantidade == 0) {
                    printf("\nA fila está vazia!\n");
                } else {
                    Peca jogada = removerFila(&fila);
                    printf("\nPeça jogada: [%c %d]\n", jogada.nome, jogada.id);
                    inserirNovaPecaFila(&fila, &contadorID);
                }
                break;
            }
            case 2: {
                if (fila.quantidade == 0) {
                    printf("\nA fila está vazia!\n");
                } else {
                    Peca reservada = removerFila(&fila);
                    push(&pilha, reservada);
                    inserirNovaPecaFila(&fila, &contadorID);
                }
                break;
            }
            case 3:
                pop(&pilha);
                break;
            case 0:
                printf("\nEncerrando o programa...\n");
                break;
            default:
                printf("\nOpção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}