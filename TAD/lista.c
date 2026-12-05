#include <stdlib.h>
#include "lista.h"

/* Cada resistor e um no da lista encadeada. */
typedef struct No {
    float valor; /* em kΩ */
    struct No *prox;
} No;

struct Lista {
    No *inicio;
    int quantidade;
};

/* ---------- Funcao interna (nao aparece no .h) ---------- */

/* Devolve o no na posicao indice (ou NULL se nao existir). */
static No *obter_no(const Lista *l, int indice) {
    No *atual = l->inicio;
    int i = 0;
    while (atual != NULL && i < indice) {
        atual = atual->prox;
        i++;
    }
    return atual;
}

/* ---------- Interface publica ---------- */

Lista *lista_criar(void) {
    Lista *l = (Lista *)malloc(sizeof(Lista));
    if (l == NULL) {
        return NULL;
    }
    l->inicio = NULL;
    l->quantidade = 0;
    return l;
}

void lista_destruir(Lista *l) {
    if (l == NULL) {
        return;
    }
    No *atual = l->inicio;
    while (atual != NULL) {
        No *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    free(l);
}

int lista_tamanho(const Lista *l) {
    return l->quantidade;
}

int lista_inserir_fim(Lista *l, float valor) {
    No *novo = (No *)malloc(sizeof(No));
    if (novo == NULL) {
        return 0;
    }
    novo->valor = valor;
    novo->prox = NULL;

    if (l->inicio == NULL) {
        l->inicio = novo;
    } else {
        No *atual = l->inicio;
        while (atual->prox != NULL) {
            atual = atual->prox;
        }
        atual->prox = novo;
    }
    l->quantidade++;
    return 1;
}

int lista_buscar(const Lista *l, float valor) {
    No *atual = l->inicio;
    int i = 0;
    while (atual != NULL) {
        if (atual->valor == valor) {
            return i;
        }
        atual = atual->prox;
        i++;
    }
    return -1;
}

int lista_obter(const Lista *l, int indice, float *valor) {
    if (indice < 0 || indice >= l->quantidade) {
        return 0;
    }
    *valor = obter_no(l, indice)->valor;
    return 1;
}

int lista_alterar(Lista *l, int indice, float valor) {
    if (indice < 0 || indice >= l->quantidade) {
        return 0;
    }
    obter_no(l, indice)->valor = valor;
    return 1;
}

int lista_remover(Lista *l, int indice) {
    No *removido;

    if (indice < 0 || indice >= l->quantidade) {
        return 0;
    }

    if (indice == 0) {
        removido = l->inicio;
        l->inicio = removido->prox;
    } else {
        No *anterior = obter_no(l, indice - 1);
        removido = anterior->prox;
        anterior->prox = removido->prox;
    }
    free(removido);
    l->quantidade--;
    return 1;
}
