#include <stdio.h>
#include "lista.h"

#define MAX_RESISTORES 10
#define LIMITE_KOHM 10.0f

/* ---------- Entrada segura ---------- */

static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static int ler_int(int *destino) {
    if (scanf("%d", destino) != 1) {
        limpar_buffer();
        return 0;
    }
    return 1;
}

static int ler_float(float *destino) {
    if (scanf("%f", destino) != 1) {
        limpar_buffer();
        return 0;
    }
    return 1;
}

/* ---------- Validacao e exibicao ---------- */

static int valor_valido(const float *valor) {
    if (*valor > LIMITE_KOHM) {
        printf("\nERRO: O valor limite e de %.0f kΩ! Tente novamente.\n", LIMITE_KOHM);
        return 0;
    }
    if (*valor < 0.0f) {
        printf("\nERRO: O valor nao pode ser negativo! Tente novamente.\n");
        return 0;
    }
    return 1;
}

static void listar(const Lista *l) {
    int total = lista_tamanho(l);

    if (total == 0) {
        printf("Vazio.");
        return;
    }
    for (int i = 0; i < total; i++) {
        float valor;
        lista_obter(l, i, &valor);
        printf("%.1f kΩ ", valor);
    }
}

/* ---------- Cores ---------- */

/* Calcula as duas primeiras faixas e o multiplicador (valor em kΩ). */
static void calcular_cores(float valor, int *cor1, int *cor2, int *mult) {
    int ohms = (int)(valor * 1000.0f + 0.5f);

    if (ohms >= 10000) {
        *cor1 = 1; *cor2 = 0; *mult = 3;
    } else if (ohms >= 1000) {
        *cor1 = ohms / 1000;
        *cor2 = (ohms / 100) % 10;
        *mult = 2;
    } else if (ohms >= 100) {
        *cor1 = ohms / 100;
        *cor2 = (ohms / 10) % 10;
        *mult = 1;
    } else {
        *cor1 = ohms / 10;
        *cor2 = ohms % 10;
        *mult = 0;
    }
}

/* Imprime o nome da cor correspondente ao digito (0 a 9). */
static void imprimir_cor(int cor_atual) {
    if (cor_atual == 0) printf("Preto");
    else if (cor_atual == 1) printf("Marrom");
    else if (cor_atual == 2) printf("Vermelho");
    else if (cor_atual == 3) printf("Laranja");
    else if (cor_atual == 4) printf("Amarelo");
    else if (cor_atual == 5) printf("Verde");
    else if (cor_atual == 6) printf("Azul");
    else if (cor_atual == 7) printf("Violeta");
    else if (cor_atual == 8) printf("Cinza");
    else if (cor_atual == 9) printf("Branco");
}

static void mostrar_cores(float valor) {
    int cor1, cor2, multiplicador;
    calcular_cores(valor, &cor1, &cor2, &multiplicador);

    printf("\n Cores: ");
    for (int j = 0; j < 3; j++) {
        int cor_atual;
        if (j == 0) cor_atual = cor1;
        else if (j == 1) cor_atual = cor2;
        else cor_atual = multiplicador;

        imprimir_cor(cor_atual);

        if (j < 2) printf(" | ");
    }
}

/* ---------- Opcoes do menu ---------- */

static void opcao_adicionar(Lista *l) {
    int livres = MAX_RESISTORES - lista_tamanho(l);
    int qtd;

    if (livres <= 0) {
        printf("\nERRO: O sistema ja atingiu o limite maximo de %d resistores!\n", MAX_RESISTORES);
        return;
    }

    printf("\nQuantos resistores deseja adicionar agora? (Espacos livres: %d): ", livres);
    if (!ler_int(&qtd)) {
        printf("\nERRO: Entrada invalida! Use apenas numeros.\n");
        return;
    }
    if (qtd <= 0 || qtd > livres) {
        printf("\nERRO: Quantidade invalida! Voce pode adicionar entre 1 e %d resistores.\n", livres);
        return;
    }

    int adicionados = 0;
    while (adicionados < qtd) {
        float valor;
        printf("\nDigite o valor do resistor %d (em kΩ, max %.0f): ", lista_tamanho(l) + 1, LIMITE_KOHM);

        if (!ler_float(&valor)) {
            printf("\nERRO: Entrada invalida! Use apenas numeros.\n");
            continue;
        }
        if (!valor_valido(&valor)) {
            continue;
        }
        if (!lista_inserir_fim(l, valor)) {
            printf("\nERRO: Memoria insuficiente!\n");
            return;
        }
        adicionados++;
    }

    printf("\nOs valores dos resistores sao: ");
    listar(l);
}

static void opcao_buscar(const Lista *l) {
    float alvo;
    int ver_cores;

    printf("\nDigite o resistor a ser buscado (em kΩ): ");
    if (!ler_float(&alvo)) {
        printf("\nERRO: Entrada invalida! Operacao cancelada.\n");
        return;
    }

    int pos = lista_buscar(l, alvo);
    if (pos < 0) {
        printf("\nNao ha esse resistor no sistema!");
        return;
    }

    printf("\nO resistor %.2f kΩ foi encontrado na posicao %d", alvo, pos);
    printf("\nDeseja checar a sequencia de cores desse resistor? (1 - Sim / 0 - Nao): ");
    if (!ler_int(&ver_cores)) {
        printf("\nEntrada invalida! Assumindo 'Nao'.\n");
        ver_cores = 0;
    }
    if (ver_cores == 1) {
        mostrar_cores(alvo);
    }
}

static void opcao_mudar(Lista *l) {
    float novo;
    int indice;
    int total = lista_tamanho(l);

    if (total == 0) {
        printf("\nNao ha resistores para alterar!\n");
        return;
    }

    printf("\nDigite o valor do novo resistor: ");
    if (!ler_float(&novo)) {
        printf("\nERRO: Entrada invalida! Operacao cancelada.\n");
        return;
    }
    if (!valor_valido(&novo)) {
        return;
    }

    printf("Digite o indice aonde ele sera alocado (0 a %d): ", total - 1);
    if (!ler_int(&indice)) {
        printf("\nERRO: Entrada invalida! Operacao cancelada.\n");
        return;
    }
    if (!lista_alterar(l, indice, novo)) {
        printf("\nIndice invalido!\n");
        return;
    }

    printf("Os novos valores dos resistores sao: ");
    listar(l);
}

static void opcao_deletar(Lista *l) {
    int indice;
    int total = lista_tamanho(l);

    if (total == 0) {
        printf("\nNao ha resistores para deletar!\n");
        return;
    }

    printf("\nDigite o indice do resistor a ser deletado (0 a %d): ", total - 1);
    if (!ler_int(&indice)) {
        printf("\nERRO: Entrada invalida! Operacao cancelada.\n");
        return;
    }
    if (!lista_remover(l, indice)) {
        printf("\nIndice invalido!\n");
        return;
    }

    printf("\nResistor deletado com sucesso!\n");
    printf("Os valores restantes sao: ");
    listar(l);
}

static void mostrar_menu(void) {
    printf("\nMenu para armazenar resistores");
    printf("\nAdicionar os resistores(1)");
    printf("\nBuscar(2)");
    printf("\nMudar(3)");
    printf("\nDeletar(4)");
    printf("\nEncerrar(5)\n");
}

int main(void) {
    Lista *lista = lista_criar();
    int opcao = 0;

    if (lista == NULL) {
        printf("ERRO: Memoria insuficiente!\n");
        return 1;
    }

    do {
        mostrar_menu();

        if (!ler_int(&opcao)) {
            printf("ERRO: Entrada invalida! Por favor, digite apenas numeros.\n");
            continue;
        }

        if (opcao == 1) {
            opcao_adicionar(lista);
        }
        else if (opcao == 2) {
            opcao_buscar(lista);
        }
        else if (opcao == 3) {
            opcao_mudar(lista);
        }
        else if (opcao == 4) {
            opcao_deletar(lista);
        }

    } while (opcao != 5);

    lista_destruir(lista);
    return 0;
}
