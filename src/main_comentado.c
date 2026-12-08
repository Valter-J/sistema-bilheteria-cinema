#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <limits.h>

/* Quantidade fixa de filmes e dimensoes das matrizes/vetores. */
#define NUM_FILMES 3
#define LINHAS 5
#define COLUNAS 6
#define CAPACIDADE_BILHETES 150
#define TAM_NOME 50
#define TAM_FILME 60
#define TAM_HORARIO 20

/* Leitura de inteiro com repeticao quando a entrada nao e numerica. */
int lerInteiro(char mensagem[]) {
    int valor;
    int resultado;
    int caractere;

    do {
        printf("%s", mensagem);
        resultado = scanf("%d", &valor);

        if (resultado != 1) {
            printf("Entrada invalida. Digite um numero inteiro.\n");
            while ((caractere = getchar()) != '\n' && caractere != EOF) {
            }
            valor = INT_MIN;
        } else {
            while ((caractere = getchar()) != '\n' && caractere != EOF) {
            }
        }
    } while (valor == INT_MIN);

    return valor;
}

/* Leitura de nome completo, incluindo espacos. */
void lerNome(char nome[], int tamanho) {
    int caractere;

    printf("Nome do cliente: ");
    if (scanf(" %49[^\n]", nome) != 1) {
        nome[0] = '\0';
    }

    while ((caractere = getchar()) != '\n' && caractere != EOF) {
    }

    nome[tamanho - 1] = '\0';
}

/* Preenche todos os assentos de todas as sessoes com D (disponivel). */
void inicializarAssentos(char assentos[NUM_FILMES][LINHAS][COLUNAS]) {
    int filme;
    int linha;
    int coluna;

    for (filme = 0; filme < NUM_FILMES; filme++) {
        for (linha = 0; linha < LINHAS; linha++) {
            for (coluna = 0; coluna < COLUNAS; coluna++) {
                assentos[filme][linha][coluna] = 'D';
            }
        }
    }
}

/* Exibe as sete operacoes exigidas no menu principal. */
void exibirMenu(void) {
    printf("\n========== BILHETERIA DE CINEMA ==========\n");
    printf("1 - Consultar filmes disponiveis\n");
    printf("2 - Visualizar assentos\n");
    printf("3 - Reservar assento e comprar ingresso\n");
    printf("4 - Consultar bilhete\n");
    printf("5 - Cancelar compra e realizar reembolso\n");
    printf("6 - Exibir relatorio de vendas\n");
    printf("7 - Sair do sistema\n");
    printf("==========================================\n");
}

/* Apresenta os filmes, horarios e precos cadastrados. */
void consultarFilmes(char filmes[NUM_FILMES][TAM_FILME],
                     char horarios[NUM_FILMES][TAM_HORARIO],
                     float precos[NUM_FILMES]) {
    int i;

    printf("\n--------------- FILMES ----------------\n");
    for (i = 0; i < NUM_FILMES; i++) {
        printf("%d - %s | Sessao: %s | Inteira: R$ %.2f | Meia: R$ %.2f\n",
               i + 1, filmes[i], horarios[i], precos[i], precos[i] * 0.5f);
    }
}

/* Mostra a matriz 5 x 6 de uma sessao especifica. */
void exibirAssentos(char assentos[NUM_FILMES][LINHAS][COLUNAS], int filme) {
    int linha;
    int coluna;

    printf("\nAssentos do filme %d (D = disponivel; X = ocupado)\n", filme + 1);
    printf("     ");
    for (coluna = 0; coluna < COLUNAS; coluna++) {
        printf("%d ", coluna + 1);
    }
    printf("\n");

    for (linha = 0; linha < LINHAS; linha++) {
        printf(" %2d  ", linha + 1);
        for (coluna = 0; coluna < COLUNAS; coluna++) {
            printf("%c ", assentos[filme][linha][coluna]);
        }
        printf("\n");
    }
}

/* Procura o numero do bilhete e retorna seu indice; -1 significa nao encontrado. */
int buscarBilhete(int numero, int numeros[], int quantidade) {
    int i;

    for (i = 0; i < quantidade; i++) {
        if (numeros[i] == numero) {
            return i;
        }
    }

    return -1;
}

/* Centraliza a apresentacao dos dados armazenados nos vetores paralelos. */
void exibirDadosBilhete(int indice,
                        int numeros[],
                        char clientes[CAPACIDADE_BILHETES][TAM_NOME],
                        int filmes[],
                        int linhas[],
                        int colunas[],
                        int tipos[],
                        int combos[],
                        float valores[],
                        int situacoes[],
                        char nomesFilmes[NUM_FILMES][TAM_FILME],
                        char horarios[NUM_FILMES][TAM_HORARIO]) {
    printf("\n------------- BILHETE -------------\n");
    printf("Numero: %d\n", numeros[indice]);
    printf("Cliente: %s\n", clientes[indice]);
    printf("Filme: %s\n", nomesFilmes[filmes[indice]]);
    printf("Horario: %s\n", horarios[filmes[indice]]);
    printf("Assento: linha %d, coluna %d\n", linhas[indice] + 1, colunas[indice] + 1);
    printf("Ingresso: %s\n", tipos[indice] == 1 ? "Inteira" : "Meia-entrada");
    printf("Combo: %s\n", combos[indice] == 1 ? "Sim" : "Nao");
    printf("Valor total: R$ %.2f\n", valores[indice]);
    printf("Situacao: %s\n", situacoes[indice] == 1 ? "Ativo" : "Cancelado");
    printf("-----------------------------------\n");
}

/* Valida filme, assento, cliente, tipo e combo; registra a compra nos vetores. */
void reservarIngresso(char assentos[NUM_FILMES][LINHAS][COLUNAS],
                      char nomesFilmes[NUM_FILMES][TAM_FILME],
                      char horarios[NUM_FILMES][TAM_HORARIO],
                      float precos[NUM_FILMES],
                      int numeros[],
                      char clientes[CAPACIDADE_BILHETES][TAM_NOME],
                      int filmes[],
                      int linhas[],
                      int colunas[],
                      int tipos[],
                      int combos[],
                      float valores[],
                      int situacoes[],
                      int controle[2],
                      float arrecadacao[3]) {
    int filme;
    int linha;
    int coluna;
    int tipo;
    int combo;
    int indice;
    float valorIngresso;
    float valorCombo = 12.0f;
    float total;

    if (controle[0] >= CAPACIDADE_BILHETES) {
        printf("Limite de armazenamento de bilhetes atingido. Nova compra indisponivel.\n");
        return;
    }

    consultarFilmes(nomesFilmes, horarios, precos);
    filme = lerInteiro("Escolha o filme (1 a 3): ") - 1;

    if (filme < 0 || filme >= NUM_FILMES) {
        printf("Filme invalido.\n");
        return;
    }

    exibirAssentos(assentos, filme);
    linha = lerInteiro("Escolha a linha (1 a 5): ") - 1;
    coluna = lerInteiro("Escolha a coluna (1 a 6): ") - 1;

    if (linha < 0 || linha >= LINHAS || coluna < 0 || coluna >= COLUNAS) {
        printf("Assento inexistente. Compra nao realizada.\n");
        return;
    }

    if (assentos[filme][linha][coluna] == 'X') {
        printf("Assento ocupado. Escolha outro lugar.\n");
        return;
    }

    lerNome(clientes[controle[0]], TAM_NOME);
    if (clientes[controle[0]][0] == '\0') {
        printf("Nome invalido. Compra nao realizada.\n");
        return;
    }

    tipo = lerInteiro("Tipo de ingresso (1 - Inteira; 2 - Meia-entrada): ");
    if (tipo != 1 && tipo != 2) {
        printf("Tipo de ingresso invalido. Compra nao realizada.\n");
        return;
    }

    combo = lerInteiro("Adicionar combo por R$ 12,00? (1 - Sim; 0 - Nao): ");
    if (combo != 0 && combo != 1) {
        printf("Opcao de combo invalida. Compra nao realizada.\n");
        return;
    }

    valorIngresso = tipo == 1 ? precos[filme] : precos[filme] * 0.5f;
    total = valorIngresso + (combo == 1 ? valorCombo : 0.0f);
    indice = controle[0];

    numeros[indice] = controle[1];
    filmes[indice] = filme;
    linhas[indice] = linha;
    colunas[indice] = coluna;
    tipos[indice] = tipo;
    combos[indice] = combo;
    valores[indice] = total;
    situacoes[indice] = 1;

    assentos[filme][linha][coluna] = 'X';
    arrecadacao[0] += valorIngresso;
    if (combo == 1) {
        arrecadacao[1] += valorCombo;
    }

    controle[0]++;
    controle[1]++;

    printf("\nCompra realizada com sucesso!\n");
    printf("Numero do bilhete: %d\n", numeros[indice]);
    printf("Total pago: R$ %.2f\n", total);
    printf("Filme: %s | Sessao: %s\n", nomesFilmes[filme], horarios[filme]);
}

/* Localiza um bilhete pelo numero e apresenta seus dados. */
void consultarBilhete(int numeros[],
                      char clientes[CAPACIDADE_BILHETES][TAM_NOME],
                      int filmes[],
                      int linhas[],
                      int colunas[],
                      int tipos[],
                      int combos[],
                      float valores[],
                      int situacoes[],
                      int controle[2],
                      char nomesFilmes[NUM_FILMES][TAM_FILME],
                      char horarios[NUM_FILMES][TAM_HORARIO]) {
    int numero;
    int indice;

    numero = lerInteiro("Informe o numero do bilhete: ");
    indice = buscarBilhete(numero, numeros, controle[0]);

    if (indice == -1) {
        printf("Bilhete nao localizado.\n");
        return;
    }

    exibirDadosBilhete(indice, numeros, clientes, filmes, linhas, colunas,
                       tipos, combos, valores, situacoes, nomesFilmes, horarios);
}

/* Cancela somente bilhete ativo, libera o assento e acumula o reembolso. */
void cancelarCompra(char assentos[NUM_FILMES][LINHAS][COLUNAS],
                    int numeros[],
                    char clientes[CAPACIDADE_BILHETES][TAM_NOME],
                    int filmes[],
                    int linhas[],
                    int colunas[],
                    int tipos[],
                    int combos[],
                    float valores[],
                    int situacoes[],
                    int controle[2],
                    float arrecadacao[3],
                    char nomesFilmes[NUM_FILMES][TAM_FILME],
                    char horarios[NUM_FILMES][TAM_HORARIO]) {
    int numero;
    int indice;
    int confirmacao;
    numero = lerInteiro("Informe o numero do bilhete para cancelamento: ");
    indice = buscarBilhete(numero, numeros, controle[0]);

    if (indice == -1) {
        printf("Bilhete nao localizado. Cancelamento nao realizado.\n");
        return;
    }

    if (situacoes[indice] == 0) {
        printf("Este bilhete ja foi cancelado anteriormente.\n");
        return;
    }

    exibirDadosBilhete(indice, numeros, clientes, filmes, linhas, colunas,
                       tipos, combos, valores, situacoes, nomesFilmes, horarios);

    confirmacao = lerInteiro("Confirmar cancelamento? (1 - Sim; 0 - Nao): ");
    if (confirmacao != 1) {
        printf("Cancelamento nao confirmado.\n");
        return;
    }

    situacoes[indice] = 0;
    assentos[filmes[indice]][linhas[indice]][colunas[indice]] = 'D';
    arrecadacao[2] += valores[indice];

    printf("Compra cancelada. Assento liberado.\n");
    printf("Reembolso integral simulado: R$ %.2f\n", valores[indice]);
}

/* Calcula quantidades ativas pelo historico e apresenta valores brutos e liquidos. */
void gerarRelatorio(int tipos[],
                    int combos[],
                    float arrecadacao[3],
                    int situacoes[],
                    int controle[2]) {
    int i;
    int ingressosAtivos = 0;
    int inteirasAtivas = 0;
    int meiasAtivas = 0;
    int combosAtivos = 0;
    int bilhetesCancelados = 0;
    float liquido;

    for (i = 0; i < controle[0]; i++) {
        if (situacoes[i] == 1) {
            ingressosAtivos++;
            if (tipos[i] == 1) {
                inteirasAtivas++;
            } else {
                meiasAtivas++;
            }
            if (combos[i] == 1) {
                combosAtivos++;
            }
        } else {
            bilhetesCancelados++;
        }
    }

    liquido = arrecadacao[0] + arrecadacao[1] - arrecadacao[2];

    printf("\n============= RELATORIO DE VENDAS =============\n");
    printf("Ingressos ativos vendidos: %d\n", ingressosAtivos);
    printf("Ingressos inteiros ativos: %d\n", inteirasAtivas);
    printf("Meias-entradas ativas: %d\n", meiasAtivas);
    printf("Combos ativos vendidos: %d\n", combosAtivos);
    printf("Bilhetes cancelados: %d\n", bilhetesCancelados);
    printf("Arrecadacao bruta com ingressos: R$ %.2f\n", arrecadacao[0]);
    printf("Arrecadacao bruta com combos: R$ %.2f\n", arrecadacao[1]);
    printf("Total de reembolsos: R$ %.2f\n", arrecadacao[2]);
    printf("Arrecadacao liquida: R$ %.2f\n", liquido);
    printf("Total de bilhetes registrados: %d\n", controle[0]);
    printf("================================================\n");
}

/* Inicializa os dados e coordena o fluxo geral por meio do menu. */
int main(void) {
    char filmes[NUM_FILMES][TAM_FILME] = {
        "Interestelar",
        "O Auto da Compadecida",
        "Divertida Mente 2"
    };
    char horarios[NUM_FILMES][TAM_HORARIO] = {
        "14:00",
        "17:00",
        "20:00"
    };
    float precos[NUM_FILMES] = {30.0f, 25.0f, 28.0f};

    char assentos[NUM_FILMES][LINHAS][COLUNAS];
    int numeros[CAPACIDADE_BILHETES];
    char clientes[CAPACIDADE_BILHETES][TAM_NOME];
    int filmesBilhetes[CAPACIDADE_BILHETES];
    int linhas[CAPACIDADE_BILHETES];
    int colunas[CAPACIDADE_BILHETES];
    int tipos[CAPACIDADE_BILHETES];
    int combos[CAPACIDADE_BILHETES];
    float valores[CAPACIDADE_BILHETES];
    int situacoes[CAPACIDADE_BILHETES];
    int controle[2] = {0, 1001};
    float arrecadacao[3] = {0.0f, 0.0f, 0.0f};
    int opcao;

    setlocale(LC_ALL, "");
    inicializarAssentos(assentos);

    do {
        exibirMenu();
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                consultarFilmes(filmes, horarios, precos);
                break;
            case 2: {
                int filme = lerInteiro("Escolha o filme (1 a 3): ") - 1;
                if (filme >= 0 && filme < NUM_FILMES) {
                    exibirAssentos(assentos, filme);
                } else {
                    printf("Filme invalido.\n");
                }
                break;
            }
            case 3:
                reservarIngresso(assentos, filmes, horarios, precos, numeros,
                                 clientes, filmesBilhetes, linhas, colunas,
                                 tipos, combos, valores, situacoes, controle,
                                 arrecadacao);
                break;
            case 4:
                consultarBilhete(numeros, clientes, filmesBilhetes, linhas,
                                 colunas, tipos, combos, valores, situacoes,
                                 controle, filmes, horarios);
                break;
            case 5:
                cancelarCompra(assentos, numeros, clientes, filmesBilhetes,
                               linhas, colunas, tipos, combos, valores,
                               situacoes, controle, arrecadacao, filmes, horarios);
                break;
            case 6:
                gerarRelatorio(tipos, combos, arrecadacao,
                               situacoes, controle);
                break;
            case 7:
                gerarRelatorio(tipos, combos, arrecadacao,
                               situacoes, controle);
                printf("Sistema encerrado. Obrigado!\n");
                break;
            default:
                printf("Opcao invalida. Escolha uma opcao de 1 a 7.\n");
        }
    } while (opcao != 7);

    return 0;
}
