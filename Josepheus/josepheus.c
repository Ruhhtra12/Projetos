#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Soldado{
    char nome[50];
    struct Soldado *proximo;
} Soldado;

typedef struct {
    Soldado *inicio;
    Soldado *fim;
    int tamanho;
} Lista;

void limparTela() {
    system("cls");
}

void pausar() {
    printf("\n");
    system("pause");
}

void inicializarLista(Lista *lista) {
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

void inserirSoldado(Lista *lista, char nome[]) {
    Soldado *novo = (Soldado *)malloc(sizeof(Soldado));
    strcpy(novo->nome, nome);

    if (lista->inicio == NULL) {
        novo->proximo = novo;
        lista->inicio = novo;
        lista->fim = novo;
    } else {
        lista->fim->proximo = novo;
        novo->proximo = lista->inicio;
        lista->fim = novo;
    }

    lista->tamanho++;
}

void mostrarSoldados(Lista *lista) {
    if (lista->inicio == NULL) {
        printf("\nNenhum soldado cadastrado.\n");
        return;
    }

    printf("\n--- SOLDADOS NO CIRCULO (%d) ---\n", lista->tamanho);
    Soldado *atual = lista->inicio;
    int numero = 1;

    do {
        printf("%d - %s\n", numero, atual->nome);
        atual = atual->proximo;
        numero++;
    } while (atual != lista->inicio);
}

Soldado *buscarPorPosicao(Lista *lista, int posicao) {
    Soldado *atual = lista->inicio;
    for (int i = 0; i < posicao; i++) {
        atual = atual->proximo;
    }

    // int i =0;
    // while(i < posicao){
    //     atual = atual->proximo;
    //     i++
    //}


    return atual;
}

Soldado *removerSoldado(Lista *lista, Soldado *alvo) {
    if (lista->tamanho == 1) {
        free(alvo);
        lista->inicio = NULL;
        lista->fim = NULL;
        lista->tamanho = 0;
        return NULL;
    }

    Soldado *anterior = lista->fim;
    Soldado *atual = lista->inicio;

    while (atual != alvo) {
        anterior = atual;
        atual = atual->proximo;
    }

    Soldado *seguinte = alvo->proximo;

    if (alvo == lista->inicio) {
        lista->inicio = seguinte;
        lista->fim->proximo = lista->inicio;
    } else if (alvo == lista->fim) {
        lista->fim = anterior;
        lista->fim->proximo = lista->inicio;
    } else {
        anterior->proximo = seguinte;
    }

    free(alvo);
    lista->tamanho--;
    return seguinte;
}

void liberarLista(Lista *lista) {
    if (lista->inicio == NULL) {
        return;
    }

    lista->fim->proximo = NULL;
    Soldado *atual = lista->inicio;

    while (atual != NULL) {
        Soldado *seguinte = atual->proximo;
        free(atual);
        atual = seguinte;
    }

    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

void executarJosepheus(Lista *lista, int posicaoInicial, int numeroSorteado) {
    Soldado *atual = buscarPorPosicao(lista, posicaoInicial);

    printf("\n--- RESULTADO DO PROBLEMA DE JOSEPHEUS ---\n");
    printf("Soldado inicial: %s\n", atual->nome);
    printf("Numero sorteado: %d\n\n", numeroSorteado);

    while (lista->tamanho > 1) {
        for (int i = 1; i < numeroSorteado; i++) {
            atual = atual->proximo;
        }
        printf("%do - %s (eliminado)\n", lista->tamanho, atual->nome);
        atual = removerSoldado(lista, atual);
    }
    printf("1o - %s (SELECIONADO)\n", lista->inicio->nome);
}

int main() {
    srand(time(NULL));

    Lista lista;
    inicializarLista(&lista);

    int opcao = -1;
    int posicaoInicial = 0;
    int numeroSorteado = 1;
    int sorteioFeito = 0;
    char nome[50];

    do {
        limparTela();
        printf("--- PROBLEMA DE JOSEPHUS ---\n");
        printf("[ 0 ] - Sair\n");
        printf("[ 1 ] - Inserir soldado\n");
        printf("[ 2 ] - Mostrar soldados\n");
        printf("[ 3 ] - Sortear o soldado que iniciara a contagem\n");
        printf("[ 4 ] - Apresentar o soldado selecionado\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 0:
                printf("\nSaindo...\n");
                break;

            case 1:
                printf("\nDigite o nome do soldado: ");
                fgets(nome, 50, stdin);
                nome[strcspn(nome, "\n")] = '\0';

                inserirSoldado(&lista, nome);
                sorteioFeito = 0;
                printf("Soldado %s inserido!\n", nome);
                break;

            case 2:
                mostrarSoldados(&lista);
                break;

            case 3:
                if (lista.inicio == NULL) {
                    printf("\nInsira soldados primeiro!\n");
                } else {
                    posicaoInicial = rand() % lista.tamanho;
                    numeroSorteado = (rand() % (lista.tamanho * 2)) + 1;
                    sorteioFeito = 1;

                    Soldado *escolhido = buscarPorPosicao(&lista, posicaoInicial);
                    printf("\nSoldado sorteado para iniciar: %s\n", escolhido->nome);
                    printf("Numero sorteado: %d\n", numeroSorteado);
                }
                break;

            case 4:
                if (lista.inicio == NULL) {
                    printf("\nInsira soldados primeiro!\n");
                } else if (!sorteioFeito) {
                    printf("\nRealize o sorteio na opcao 3 primeiro!\n");
                } else {
                    executarJosepheus(&lista, posicaoInicial, numeroSorteado);
                    sorteioFeito = 0;
                }
                break;

            default:
                printf("\nOpcao invalida!\n");
                break;
        }

        if (opcao != 0) {
            pausar();
        }
    } while (opcao != 0);

    liberarLista(&lista);
    return 0;
}