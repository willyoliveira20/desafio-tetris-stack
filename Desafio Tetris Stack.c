#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PECAS 5

typedef struct {
    char tipo; // Tipo da peça: 'I', 'O', 'T', 'L', 'J', 'S', 'Z'
    int id;    // Identificador único
} Peca;

/*
===============================================================================
NIVEL NOVATO - FILA CIRCULAR
===============================================================================
*/

typedef struct {
    Peca pecas[MAX_PECAS];
    int inicio;
    int fim;
    int tamanho;
} FilaCircular;

void inicializaFila(FilaCircular *fila) {
    fila->inicio = 0;
    fila->fim = 0;
    fila->tamanho = 0;
}

int filaCheia(FilaCircular *fila) {
    return fila->tamanho == MAX_PECAS;
}

int filaVazia(FilaCircular *fila) {
    return fila->tamanho == 0;
}

int inserirFila(FilaCircular *fila, Peca peca) {
    if (filaCheia(fila)) {
        printf("Fila cheia! Nao pode inserir.\n");
        return 0;
    }
    fila->pecas[fila->fim] = peca;
    fila->fim = (fila->fim + 1) % MAX_PECAS;
    fila->tamanho++;
    return 1;
}

int removerFila(FilaCircular *fila, Peca *peca) {
    if (filaVazia(fila)) {
        printf("Fila vazia! Nao pode remover.\n");
        return 0;
    }
    *peca = fila->pecas[fila->inicio];
    fila->inicio = (fila->inicio + 1) % MAX_PECAS;
    fila->tamanho--;
    return 1;
}

void exibirFila(FilaCircular *fila) {
    if (filaVazia(fila)) {
        printf("Fila vazia.\n");
        return;
    }
    printf("Fila atual: ");
    int i = fila->inicio;
    for (int cont = 0; cont < fila->tamanho; cont++) {
        printf("[%c%d] ", fila->pecas[i].tipo, fila->pecas[i].id);
        i = (i + 1) % MAX_PECAS;
    }
    printf("\n");
}

/*
===============================================================================
NIVEL INTERMEDIARIO - PILHA
===============================================================================
*/

typedef struct No {
    Peca peca;
    struct No *proximo;
} No;

typedef struct {
    No *topo;
    int tamanho;
} Pilha;

void inicializaPilha(Pilha *pilha) {
    pilha->topo = NULL;
    pilha->tamanho = 0;
}

int pilhaVazia(Pilha *pilha) {
    return pilha->topo == NULL;
}

int empilhar(Pilha *pilha, Peca peca) {
    No *novo = (No *)malloc(sizeof(No));
    if (!novo) {
        printf("Erro de memoria!\n");
        return 0;
    }
    novo->peca = peca;
    novo->proximo = pilha->topo;
    pilha->topo = novo;
    pilha->tamanho++;
    return 1;
}

int desempilhar(Pilha *pilha, Peca *peca) {
    if (pilhaVazia(pilha)) {
        printf("Pilha vazia! Nao pode desempilhar.\n");
        return 0;
    }
    No *temp = pilha->topo;
    *peca = temp->peca;
    pilha->topo = temp->proximo;
    free(temp);
    pilha->tamanho--;
    return 1;
}

void exibirPilha(Pilha *pilha) {
    if (pilhaVazia(pilha)) {
        printf("Pilha vazia.\n");
        return;
    }
    printf("Pilha atual (topo -> base): ");
    No *atual = pilha->topo;
    while (atual != NULL) {
        printf("[%c%d] ", atual->peca.tipo, atual->peca.id);
        atual = atual->proximo;
    }
    printf("\n");
}

void liberarPilha(Pilha *pilha) {
    No *atual = pilha->topo;
    while (atual != NULL) {
        No *prox = atual->proximo;
        free(atual);
        atual = prox;
    }
    pilha->topo = NULL;
    pilha->tamanho = 0;
}

/*
===============================================================================
NIVEL AVANCADO - INTERACAO E TROCAS ENTRE FILA E PILHA
===============================================================================
*/

// Função auxiliar para escolher tipo aleatório de peça
char escolherTipo() {
    char tipos[] = {'I', 'O', 'T', 'L', 'J', 'S', 'Z'};
    int idx = rand() % 7;
    return tipos[idx];
}

// Menu principal do jogo
void menuPrincipal() {
    printf("\n--- Jogo Tetris Stack ---\n");
    printf("1 - Exibir fila de pecas\n");
    printf("2 - Exibir pilha de reserva\n");
    printf("3 - Jogar uma peca (remover da fila)\n");
    printf("4 - Inserir nova peca na fila\n");
    printf("5 - Reservar peca (mover da fila para pilha)\n");
    printf("6 - Usar peca da pilha (remover do topo da pilha)\n");
    printf("7 - Trocar pecas (topo da pilha <-> frente da fila)\n");
    printf("0 - Sair\n");
    printf("Escolha: ");
}

int main() {
    FilaCircular fila;
    Pilha reserva;
    Peca peca;

    int opcao;
    int idPeca = 1;

    srand(time(NULL));

    inicializaFila(&fila);
    inicializaPilha(&reserva);

    // Iniciar fila cheia com pecas aleatórias
    for (int i = 0; i < MAX_PECAS; i++) {
        peca.tipo = escolherTipo();
        peca.id = idPeca++;
        inserirFila(&fila, peca);
    }

    do {
        menuPrincipal();
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                exibirFila(&fila);
                break;
            case 2:
                exibirPilha(&reserva);
                break;
            case 3:
                if (removerFila(&fila, &peca)) {
                    printf("Jogou a peca [%c%d]\n", peca.tipo, peca.id);
                }
                break;
            case 4:
                if (!filaCheia(&fila)) {
                    peca.tipo = escolherTipo();
                    peca.id = idPeca++;
                    if (inserirFila(&fila, peca)) {
                        printf("Nova peca [%c%d] inserida na fila\n", peca.tipo, peca.id);
                    }
                } else {
                    printf("Fila esta cheia! Nao pode inserir.\n");
                }
                break;
            case 5:
                if (!filaVazia(&fila)) {
                    if (removerFila(&fila, &peca)) {
                        if (empilhar(&reserva, peca)) {
                            printf("Peca [%c%d] reservada na pilha\n", peca.tipo, peca.id);
                        }
                    }
                } else {
                    printf("Fila vazia! Nada para reservar.\n");
                }
                break;
            case 6:
                if (desempilhar(&reserva, &peca)) {
                    printf("Usou a peca [%c%d] da pilha\n", peca.tipo, peca.id);
                }
                break;
            case 7:
                if (!filaVazia(&fila) && !pilhaVazia(&reserva)) {
                    Peca pecaFila, pecaPilha;
                    removerFila(&fila, &pecaFila);
                    desempilhar(&reserva, &pecaPilha);
                    inserirFila(&fila, pecaPilha);
                    empilhar(&reserva, pecaFila);
                    printf("Trocadas pecas topo pilha [%c%d] e frente fila [%c%d]\n",
                           pecaPilha.tipo, pecaPilha.id, pecaFila.tipo, pecaFila.id);
                } else {
                    printf("Impossivel trocar: verificar se fila e pilha nao estao vazias\n");
                }
                break;
            case 0:
                printf("Saindo do jogo.\n");
                break;
            default:
                printf("Opcao invalida\n");
        }

    } while (opcao != 0);

    liberarPilha(&reserva);

    return 0;
}
