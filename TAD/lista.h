#ifndef LISTA_H
#define LISTA_H

/*
 * TAD Lista de resistores (valores em kΩ), implementada como lista encadeada.
 *
 * O tipo Lista e opaco: quem usa este modulo so enxerga um ponteiro e
 * so pode mexer na lista pelas funcoes abaixo. A definicao da struct
 * fica escondida em lista.c.
 *
 * As posicoes (indices) comecam em 0.
 */

typedef struct Lista Lista;

/* Cria uma lista vazia. Retorna NULL se faltar memoria. */
Lista *lista_criar(void);

/* Libera todos os nos e a propria lista. Aceita NULL. */
void lista_destruir(Lista *l);

/* Quantidade de elementos na lista. */
int lista_tamanho(const Lista *l);

/* Insere no fim. Retorna 1 se deu certo, 0 se faltou memoria. */
int lista_inserir_fim(Lista *l, float valor);

/* Posicao da primeira ocorrencia do valor, ou -1 se nao existir. */
int lista_buscar(const Lista *l, float valor);

/* Le o valor da posicao indice e grava em *valor.
 * Retorna 1 se deu certo, 0 se o indice for invalido. */
int lista_obter(const Lista *l, int indice, float *valor);

/* Troca o valor da posicao indice.
 * Retorna 1 se deu certo, 0 se o indice for invalido. */
int lista_alterar(Lista *l, int indice, float valor);

/* Remove o elemento da posicao indice.
 * Retorna 1 se deu certo, 0 se o indice for invalido. */
int lista_remover(Lista *l, int indice);

#endif
