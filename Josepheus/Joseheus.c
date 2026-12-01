/*
 * ============================================================================
 * Trabalho de Estruturas de Dados - Problema de Josephus
 * Implementacao em C (padrao C11) usando Lista Encadeada Circular.
 * ============================================================================
 *
 * Descricao do problema (Tenenbaum, 1995):
 * Um grupo de soldados forma um circulo. Um soldado e sorteado para iniciar
 * a contagem no sentido horario e um numero n e sorteado em um chapeu.
 * A cada vez que a contagem alcanca n, o soldado e removido do circulo e a
 * contagem recomeca no soldado seguinte. O ultimo soldado que restar escapa
 * com o unico cavalo disponivel para buscar reforcos.
 *
 * Compilacao sugerida:
 *   gcc -Wall -Wextra -std=c11 -O2 josephus.c -o josephus -lm
 */

#include <stdio.h>   /* Funcoes de entrada e saida: printf, scanf, fgets, getchar */
#include <stdlib.h>  /* Alocacao dinamica (malloc, free) e numeros aleatorios (rand, srand) */
#include <string.h>  /* Manipulacao de strings: strncpy, strlen */
#include <time.h>    /* Funcao time() usada como semente para srand() */

/* Tamanho maximo do nome de cada soldado (incluindo o caractere '\0') */
#define TAM_NOME 50

/* ============================================================================
 * ESTRUTURAS DE DADOS (LISTA ENCADEADA CIRCULAR)
 * ============================================================================ */

/*
 * Estrutura de cada no da lista circular.
 * Cada no representa um soldado no circulo e guarda um ponteiro 'prox'
 * apontando para o proximo soldado no sentido horario.
 */
typedef struct Soldado {
    char nome[TAM_NOME];     /* Nome do soldado */
    struct Soldado *prox;    /* Ponteiro para o proximo soldado do circulo */
} Soldado;

/*
 * Estrutura descritora da lista circular.
 * Mantem ponteiros para o primeiro ('inicio') e ultimo ('fim') soldados,
 * alem do contador de elementos ('tamanho').
 *
 * Regra da circularidade:
 * - Quando a lista esta vazia: inicio == NULL, fim == NULL, tamanho == 0.
 * - Quando nao esta vazia: fim->prox sempre aponta para inicio.
 */
typedef struct ListaCircular {
    Soldado *inicio;         /* Aponta para o primeiro soldado da roda */
    Soldado *fim;            /* Aponta para o ultimo soldado (fim->prox == inicio) */
    int tamanho;             /* Quantidade atual de soldados no circulo */
} ListaCircular;

/* ============================================================================
 * FUNCOES AUXILIARES DE ENTRADA (VALIDACAO DO TECLADO)
 * ============================================================================ */

/*
 * Limpa os caracteres que sobraram no buffer de entrada (stdin).
 * Isso evita que letras digitadas por engano ou o '\n' do ENTER
 * causem loop infinito no scanf ou atrapalhem o fgets seguinte.
 */
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Apenas consome e descarta os caracteres restantes */
    }
}

/*
 * Le um numero inteiro com validacao.
 * Se o usuario digitar uma letra em vez de numero, limpa o buffer
 * e pede novamente, evitando loop infinito.
 * Retorna 1 se leu com sucesso ou 0 se chegou ao fim da entrada (EOF).
 */
int lerInteiro(int *valor) {
    int resultado;

    while ((resultado = scanf("%d", valor)) != 1) {
        if (resultado == EOF) {
            return 0; /* Fim da entrada padrao */
        }
        limparBuffer();
        printf("Entrada invalida! Digite apenas um numero inteiro: ");
    }

    /* Limpa o '\n' que fica no buffer apos o scanf */
    limparBuffer();
    return 1;
}

/*
 * Le o nome do soldado de forma segura usando fgets.
 * Remove o '\n' final e impede que o usuario cadastre um nome vazio.
 * Retorna 1 em caso de sucesso ou 0 em caso de EOF.
 */
int lerNome(char *destino, int tamanho) {
    while (1) {
        if (fgets(destino, tamanho, stdin) == NULL) {
            return 0;
        }

        size_t len = strlen(destino);

        /* Se o '\n' coube na string, substitui por '\0' */
        if (len > 0 && destino[len - 1] == '\n') {
            destino[len - 1] = '\0';
            len--;
        } else {
            /* Se o nome digitado foi maior que o limite, limpa o restante da linha */
            limparBuffer();
        }

        /* Remove possivel '\r' em sistemas Windows */
        if (len > 0 && destino[len - 1] == '\r') {
            destino[len - 1] = '\0';
            len--;
        }

        /* Verifica se o usuario realmente digitou algum caractere */
        if (len > 0) {
            return 1;
        }

        printf("Nome vazio nao e permitido. Digite o nome do soldado: ");
    }
}

/* ============================================================================
 * FUNCOES PADROES DA LISTA ENCADEADA CIRCULAR
 * ============================================================================ */

/*
 * Inicializa a lista circular como vazia.
 * Deve ser chamada antes de qualquer outra operacao na lista.
 */
void inicializarLista(ListaCircular *lista) {
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

/*
 * Verifica se a lista circular esta vazia.
 * Retorna 1 se estiver vazia e 0 caso contrario.
 */
int listaVazia(const ListaCircular *lista) {
    return (lista->inicio == NULL || lista->tamanho == 0);
}

/*
 * Insere um novo soldado no final da lista circular.
 * Aloca memoria dinamicamente com malloc e ajusta os ponteiros
 * para manter a lista sempre circular (fim->prox == inicio).
 * Retorna 1 se inseriu com sucesso ou 0 se faltou memoria.
 */
int inserirSoldado(ListaCircular *lista, const char *nome) {
    /* Aloca dinamicamente memoria para o novo no (soldado) */
    Soldado *novo = (Soldado *)malloc(sizeof(Soldado));
    if (novo == NULL) {
        /* Falha na alocacao de memoria */
        return 0;
    }

    /* Copia o nome garantindo o terminador nulo '\0' no final */
    strncpy(novo->nome, nome, TAM_NOME - 1);
    novo->nome[TAM_NOME - 1] = '\0';

    if (listaVazia(lista)) {
        /*
         * Caso 1: Lista vazia.
         * O primeiro soldado aponta para ele mesmo (novo->prox = novo),
         * formando um circulo de 1 unico elemento.
         */
        novo->prox = novo;
        lista->inicio = novo;
        lista->fim = novo;
    } else {
        /*
         * Caso 2: Lista ja possui soldados.
         * 1) O antigo ultimo soldado passa a apontar para o novo.
         * 2) O novo soldado aponta para o inicio, fechando o circulo.
         * 3) O ponteiro 'fim' e atualizado para o novo soldado.
         */
        lista->fim->prox = novo;
        novo->prox = lista->inicio;
        lista->fim = novo;
    }

    lista->tamanho++;
    return 1;
}

/*
 * Percorre a lista circular a partir do 'inicio' e exibe todos os soldados.
 * Como a lista e circular, usa-se do-while parando quando o ponteiro
 * volta ao 'inicio'.
 */
void mostrarSoldados(const ListaCircular *lista) {
    if (listaVazia(lista)) {
        printf("\nNenhum soldado cadastrado no circulo.\n");
        return;
    }

    printf("\n--- SOLDADOS NO CIRCULO (%d) ---\n", lista->tamanho);

    const Soldado *atual = lista->inicio;
    int numero = 1;

    do {
        printf("%d - %s\n", numero, atual->nome);
        atual = atual->prox; /* Avanca para o proximo soldado no sentido horario */
        numero++;
    } while (atual != lista->inicio); /* Para quando completa a volta ao inicio */

    printf("(Circulo fechado: %s -> %s)\n", lista->fim->nome, lista->inicio->nome);
}

/*
 * Busca e retorna o ponteiro para o soldado na posicao informada (0 ate tamanho - 1).
 * Usada para localizar o soldado inicial sorteado.
 */
Soldado *buscarPorPosicao(const ListaCircular *lista, int posicao) {
    if (listaVazia(lista) || posicao < 0) {
        return NULL;
    }

    /* O operador modulo garante uma posicao valida dentro da quantidade atual */
    int passos = posicao % lista->tamanho;
    Soldado *atual = lista->inicio;

    for (int i = 0; i < passos; i++) {
        atual = atual->prox;
    }

    return atual;
}

/*
 * Remove um soldado especifico ('alvo') da lista circular e libera sua memoria.
 * Trata todos os casos de borda da lista circular:
 *   1) Lista com apenas 1 soldado.
 *   2) Remocao do primeiro soldado ('inicio').
 *   3) Remocao do ultimo soldado ('fim').
 *   4) Remocao de um soldado no meio da lista.
 *
 * Retorna o ponteiro para o soldado seguinte ao removido (para continuar a contagem),
 * ou NULL se a lista ficou vazia ou o alvo nao foi encontrado.
 */
Soldado *removerSoldado(ListaCircular *lista, Soldado *alvo) {
    if (listaVazia(lista) || alvo == NULL) {
        return NULL;
    }

    /* Caso de borda: apenas 1 soldado restante no circulo */
    if (lista->tamanho == 1) {
        if (lista->inicio != alvo) {
            return NULL;
        }
        free(alvo);          /* Libera a memoria do unico no */
        lista->inicio = NULL;
        lista->fim = NULL;
        lista->tamanho = 0;
        return NULL;
    }

    /*
     * Procura o no 'alvo' mantendo um ponteiro 'ant' para o no anterior.
     * Como a lista e circular, o no anterior ao 'inicio' e exatamente o 'fim'.
     */
    Soldado *ant = lista->fim;
    Soldado *atual = lista->inicio;
    int encontrado = 0;

    for (int i = 0; i < lista->tamanho; i++) {
        if (atual == alvo) {
            encontrado = 1;
            break;
        }
        ant = atual;         /* 'ant' acompanha um passo atras de 'atual' */
        atual = atual->prox; /* 'atual' avanca no circulo */
    }

    if (!encontrado) {
        return NULL;
    }

    /*
     * Guarda o proximo soldado ANTES de dar free(alvo),
     * para nao perder a referencia (evita dangling pointer).
     */
    Soldado *proximo = alvo->prox;

    if (alvo == lista->inicio) {
        /*
         * Remocao do inicio (cabeca):
         * O inicio passa a ser o proximo e o fim aponta para o novo inicio.
         */
        lista->inicio = proximo;
        lista->fim->prox = lista->inicio;
    } else if (alvo == lista->fim) {
        /*
         * Remocao do fim (cauda):
         * O anterior vira o novo fim e passa a apontar para o inicio.
         */
        lista->fim = ant;
        lista->fim->prox = lista->inicio;
    } else {
        /*
         * Remocao no meio da lista:
         * O anterior "pula" o no atual e aponta diretamente para o proximo.
         */
        ant->prox = proximo;
    }

    /* Libera a memoria do soldado removido e diminui o tamanho da lista */
    free(alvo);
    lista->tamanho--;

    /* Retorna o proximo soldado, de onde a contagem vai recomecar */
    return proximo;
}

/*
 * Libera toda a memoria alocada pelos nos restantes da lista circular.
 * Garante que o programa termine com zero vazamentos de memoria (memory leaks).
 */
void liberarLista(ListaCircular *lista) {
    if (listaVazia(lista)) {
        lista->inicio = NULL;
        lista->fim = NULL;
        lista->tamanho = 0;
        return;
    }

    /*
     * Quebra a ligacao circular (fim->prox = NULL) para transformar
     * temporariamente em uma lista linear e percorrer ate NULL com seguranca.
     */
    lista->fim->prox = NULL;

    Soldado *atual = lista->inicio;
    while (atual != NULL) {
        Soldado *proximo = atual->prox; /* Salva o proximo antes de liberar */
        free(atual);                    /* Libera o no atual */
        atual = proximo;                /* Avanca para o proximo */
    }

    /* Zera os ponteiros da lista para evitar ponteiros pendentes */
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

/* ============================================================================
 * LOGICA DO PROBLEMA DE JOSEPHUS
 * ============================================================================ */

/*
 * Sorteia o indice do soldado que iniciara a contagem e o numero n no chapeu.
 * - posInicial fica entre 0 e (tamanho - 1).
 * - numeroN fica entre 1 e (tamanho * 2), garantindo n >= 1.
 */
void sortearInicioENumero(const ListaCircular *lista, int *posInicial, int *numeroN) {
    *posInicial = rand() % lista->tamanho;

    /* Sorteia um passo n positivo (no minimo 1) */
    int limiteN = (lista->tamanho > 1) ? (lista->tamanho * 2) : 5;
    *numeroN = (rand() % limiteN) + 1;
}

/*
 * Executa o algoritmo de Josephus sobre a lista circular.
 *
 * A cada rodada:
 * - Conta 'numeroN' soldados no sentido horario (incluindo o soldado atual).
 * - O soldado onde a contagem atinge 'numeroN' e eliminado da lista.
 * - Exibe a numeracao decrescente (ex.: 5o, 4o, 3o, 2o...) ate chegar em 1o.
 * - A contagem reinicia no soldado imediatamente seguinte ao eliminado.
 * - Quando resta apenas 1 soldado, ele e o 1o colocado (selecionado para escapar).
 */
void executarJosephus(ListaCircular *lista, int posInicial, int numeroN) {
    Soldado *atual = buscarPorPosicao(lista, posInicial);
    if (atual == NULL) {
        printf("\nErro: nao foi possivel localizar o soldado sorteado.\n");
        return;
    }

    printf("\n==================================================\n");
    printf("        RESULTADO DO PROBLEMA DE JOSEPHUS\n");
    printf("==================================================\n");
    printf("Soldado que iniciou a contagem : %s\n", atual->nome);
    printf("Numero n sorteado no chapeu    : %d\n", numeroN);
    printf("--------------------------------------------------\n");
    printf("Sequencia de eliminacao (decrescente ate o 1o):\n");

    /*
     * Continua eliminando enquanto houver mais de 1 soldado no circulo.
     * A variavel 'lista->tamanho' ja serve como a numeracao decrescente:
     * se ha 5 soldados, o primeiro eliminado e o 5o, depois o 4o, 3o, 2o...
     */
    while (lista->tamanho > 1) {
        /*
         * O soldado 'atual' ja conta como o passo 1.
         * Portanto, avancamos (numeroN - 1) vezes no sentido horario
         * para chegar exatamente no n-esimo soldado.
         */
        for (int passo = 1; passo < numeroN; passo++) {
            atual = atual->prox;
        }

        /* Mostra a posicao decrescente atual e o soldado escolhido para sair */
        printf("  %do - %s (eliminado)\n", lista->tamanho, atual->nome);

        /*
         * Remove o soldado da lista circular (liberando sua memoria)
         * e recebe o ponteiro do soldado seguinte para reiniciar a contagem.
         */
        atual = removerSoldado(lista, atual);
    }

    /* Ao sair do while, resta exatamente 1 soldado na lista: o 1o lugar! */
    if (lista->inicio != NULL) {
        printf("  1o - %s (SELECIONADO - escapa com o cavalo!)\n", lista->inicio->nome);
        printf("--------------------------------------------------\n");
        printf("Soldado selecionado para escapar: %s\n", lista->inicio->nome);
    }
    printf("==================================================\n");
}

/* ============================================================================
 * MENU PRINCIPAL
 * ============================================================================ */

/*
 * Exibe as opcoes do menu conforme solicitado no enunciado.
 */
void exibirMenu(void) {
    printf("\n==================================================\n");
    printf("          PROBLEMA DE JOSEPHUS - MENU\n");
    printf("==================================================\n");
    printf("[ 0 ] - Sair\n");
    printf("[ 1 ] - Inserir soldado\n");
    printf("[ 2 ] - Mostrar soldados\n");
    printf("[ 3 ] - Sortear o soldado que iniciara a contagem\n");
    printf("[ 4 ] - Apresentar o soldado selecionado\n");
    printf("==================================================\n");
    printf("Escolha uma opcao: ");
}

int main(void) {
    /* Inicializa o gerador de numeros aleatorios com o horario atual */
    srand((unsigned int)time(NULL));

    ListaCircular lista;
    inicializarLista(&lista);

    int opcao = -1;
    int posInicial = 0;     /* Indice do soldado sorteado para iniciar a contagem */
    int numeroN = 1;        /* Numero n sorteado no chapeu */
    int sorteioFeito = 0;   /* Flag: 0 = ainda nao sorteou, 1 = sorteio pronto */
    char nome[TAM_NOME];

    /* Loop principal do menu ate o usuario escolher [ 0 ] - Sair */
    do {
        exibirMenu();

        if (!lerInteiro(&opcao)) {
            printf("\nFim da entrada detectado. Encerrando...\n");
            break;
        }

        switch (opcao) {
            case 0:
                printf("\nSaindo do programa...\n");
                break;

            case 1:
                printf("\nDigite o nome do soldado: ");
                if (!lerNome(nome, TAM_NOME)) {
                    printf("\nFim da entrada detectado. Encerrando...\n");
                    opcao = 0;
                    break;
                }

                if (inserirSoldado(&lista, nome)) {
                    /* Ao inserir novo soldado, invalida sorteio anterior */
                    sorteioFeito = 0;
                    printf("Soldado \"%s\" inserido com sucesso! (Total: %d)\n",
                           nome, lista.tamanho);
                } else {
                    printf("Erro: nao foi possivel alocar memoria para o soldado.\n");
                }
                break;

            case 2:
                mostrarSoldados(&lista);
                break;

            case 3:
                if (listaVazia(&lista)) {
                    printf("\nO circulo esta vazio! Insira soldados na opcao [ 1 ] primeiro.\n");
                } else {
                    sortearInicioENumero(&lista, &posInicial, &numeroN);
                    Soldado *escolhido = buscarPorPosicao(&lista, posInicial);
                    sorteioFeito = 1;

                    printf("\n--- SORTEIO REALIZADO ---\n");
                    printf("Soldado que iniciara a contagem: %s\n", escolhido->nome);
                    printf("Numero n sorteado no chapeu    : %d\n", numeroN);
                    printf("Use a opcao [ 4 ] para apresentar o resultado.\n");
                }
                break;

            case 4:
                if (listaVazia(&lista)) {
                    printf("\nO circulo esta vazio! Insira soldados na opcao [ 1 ] primeiro.\n");
                } else if (!sorteioFeito) {
                    printf("\nSorteio ainda nao realizado! Use a opcao [ 3 ] primeiro.\n");
                } else {
                    executarJosephus(&lista, posInicial, numeroN);
                    /* Apos concluir a simulacao, exige novo sorteio para outra rodada */
                    sorteioFeito = 0;
                }
                break;

            default:
                printf("\nOpcao invalida! Escolha um numero entre 0 e 4.\n");
                break;
        }
    } while (opcao != 0);

    /* Libera toda a memoria restante antes de finalizar o programa */
    liberarLista(&lista);
    return 0;
}
