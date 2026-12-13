#include <stdio.h>
#include <stdlib.h>

#define CAPACIDADE_INICIAL 4
#define LIMITE_KOHM 10.0f

typedef struct {
    float valor; 
} Resistor;

typedef struct {
    Resistor *itens;
    int quantidade;
    int capacidade;
} Sistema;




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



static int sistema_criar(Sistema *s) {
    s->itens = malloc(CAPACIDADE_INICIAL * sizeof(Resistor));
    if (s->itens == NULL) {
        s->quantidade = 0;
        s->capacidade = 0;
        return 0;
    }
    s->quantidade = 0;
    s->capacidade = CAPACIDADE_INICIAL;
    return 1;
}

static void sistema_destruir(Sistema *s) {
    free(s->itens);
    s->itens = NULL;
    s->quantidade = 0;
    s->capacidade = 0;
}

static int sistema_expandir(Sistema *s) {
    int nova_cap = s->capacidade * 2;
    Resistor *novo = realloc(s->itens, nova_cap * sizeof(Resistor));
    if (novo == NULL) {
        return 0; /* o vetor antigo continua valido */
    }
    s->itens = novo;
    s->capacidade = nova_cap;
    return 1;
}

static int sistema_inserir(Sistema *s, float valor) {
    if (s->quantidade == s->capacidade && !sistema_expandir(s)) {
        return 0;
    }
    s->itens[s->quantidade].valor = valor;
    s->quantidade++;
    return 1;
}

static int sistema_buscar(const Sistema *s, float valor) {
    for (int i = 0; i < s->quantidade; i++) {
        if (s->itens[i].valor == valor) {
            return i;
        }
    }
    return -1;
}

static int sistema_alterar(Sistema *s, int indice, float valor) {
    if (indice < 0 || indice >= s->quantidade) {
        return 0;
    }
    s->itens[indice].valor = valor;
    return 1;
}

static int sistema_remover(Sistema *s, int indice) {
    if (indice < 0 || indice >= s->quantidade) {
        return 0;
    }
    for (int i = indice; i < s->quantidade - 1; i++) {
        s->itens[i] = s->itens[i + 1];
    }
    s->quantidade--;
    return 1;
}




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

static void listar(const Sistema *s) {
    if (s->quantidade == 0) {
        printf("Vazio.");
        return;
    }
    for (int i = 0; i < s->quantidade; i++) {
        printf("%.1f kΩ ", s->itens[i].valor);
    }
}

static void calcular_cores(const Resistor *r, int *cor1, int *cor2, int *mult) {
    int ohms = (int)(r->valor * 1000.0f + 0.5f);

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

static void mostrar_cores(const Resistor *r) {
    int cor1, cor2, multiplicador;
    calcular_cores(r, &cor1, &cor2, &multiplicador);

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

static void opcao_adicionar(Sistema *s) {
    int qtd;

    printf("\nQuantos resistores deseja adicionar agora? ");
    if (!ler_int(&qtd)) {
        printf("\nERRO: Entrada invalida! Use apenas numeros.\n");
        return;
    }
    if (qtd <= 0) {
        printf("\nERRO: Quantidade invalida! Digite um numero maior que zero.\n");
        return;
    }

    int adicionados = 0;
    while (adicionados < qtd) {
        float valor;
        printf("\nDigite o valor do resistor %d (em kΩ, max %.0f): ", s->quantidade + 1, LIMITE_KOHM);

        if (!ler_float(&valor)) {
            printf("\nERRO: Entrada invalida! Use apenas numeros.\n");
            continue;
        }
        if (!valor_valido(&valor)) {
            continue;
        }
        if (!sistema_inserir(s, valor)) {
            printf("\nERRO: Memoria insuficiente! Nao foi possivel adicionar mais resistores.\n");
            break;
        }
        adicionados++;
    }

    printf("\nOs valores dos resistores sao: ");
    listar(s);
}

static void opcao_buscar(const Sistema *s) {
    float alvo;
    int ver_cores;

    printf("\nDigite o resistor a ser buscado (em kΩ): ");
    if (!ler_float(&alvo)) {
        printf("\nERRO: Entrada invalida! Operacao cancelada.\n");
        return;
    }

    int pos = sistema_buscar(s, alvo);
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
        mostrar_cores(&s->itens[pos]);
    }
}

static void opcao_mudar(Sistema *s) {
    float novo;
    int indice;

    if (s->quantidade == 0) {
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

    printf("Digite o indice aonde ele sera alocado (0 a %d): ", s->quantidade - 1);
    if (!ler_int(&indice)) {
        printf("\nERRO: Entrada invalida! Operacao cancelada.\n");
        return;
    }
    if (!sistema_alterar(s, indice, novo)) {
        printf("\nIndice invalido!\n");
        return;
    }

    printf("Os novos valores dos resistores sao: ");
    listar(s);
}

static void opcao_deletar(Sistema *s) {
    int indice;

    if (s->quantidade == 0) {
        printf("\nNao ha resistores para deletar!\n");
        return;
    }

    printf("\nDigite o indice do resistor a ser deletado (0 a %d): ", s->quantidade - 1);
    if (!ler_int(&indice)) {
        printf("\nERRO: Entrada invalida! Operacao cancelada.\n");
        return;
    }
    if (!sistema_remover(s, indice)) {
        printf("\nIndice invalido!\n");
        return;
    }

    printf("\nResistor deletado com sucesso!\n");
    printf("Os valores restantes sao: ");
    listar(s);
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
    Sistema sistema;
    int opcao = 0;

    if (!sistema_criar(&sistema)) {
        printf("ERRO: Nao foi possivel alocar memoria para o sistema.\n");
        return 1;
    }

    do {
        mostrar_menu();

        if (!ler_int(&opcao)) {
            printf("ERRO: Entrada invalida! Por favor, digite apenas numeros.\n");
            continue;
        }

        if (opcao == 1) {
            opcao_adicionar(&sistema);
        }
        else if (opcao == 2) {
            opcao_buscar(&sistema);
        }
        else if (opcao == 3) {
            opcao_mudar(&sistema);
        }
        else if (opcao == 4) {
            opcao_deletar(&sistema);
        }
    } while (opcao != 5);

    sistema_destruir(&sistema);
    return 0;
}