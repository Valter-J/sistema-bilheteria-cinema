#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>

#define NUM_FILMES 3
#define LINHAS 5
#define COLUNAS 6
#define CAPACIDADE_BILHETES 150
#define TAM_NOME 50
#define TAM_FILME 60
#define TAM_HORARIO 20
#define PRECO_COMBO 12.0f
#define TOTAL_REGISTROS 0
#define PROXIMO_NUMERO 1
#define ARRECADACAO_INGRESSOS 0
#define ARRECADACAO_COMBOS 1
#define TOTAL_REEMBOLSOS 2
#define ATIVO 1
#define CANCELADO 0

int lerInteiro(char mensagem[]);
int lerNome(char nome[], int tamanho);
void inicializarAssentos(char assentos[NUM_FILMES][LINHAS][COLUNAS]);
void exibirMenu(void);
void consultarFilmes(char filmes[NUM_FILMES][TAM_FILME],
                     char horarios[NUM_FILMES][TAM_HORARIO],
                     float precos[NUM_FILMES]);
void exibirAssentos(char assentos[NUM_FILMES][LINHAS][COLUNAS], int filme);
int buscarBilhete(int numero, int numeros[], int quantidade);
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
                        char filmesCatalogo[NUM_FILMES][TAM_FILME],
                        char horarios[NUM_FILMES][TAM_HORARIO]);
void reservarIngresso(char assentos[NUM_FILMES][LINHAS][COLUNAS],
                      char filmesCatalogo[NUM_FILMES][TAM_FILME],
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
                      float arrecadacao[3]);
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
                      char filmesCatalogo[NUM_FILMES][TAM_FILME],
                      char horarios[NUM_FILMES][TAM_HORARIO]);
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
                    char filmesCatalogo[NUM_FILMES][TAM_FILME],
                    char horarios[NUM_FILMES][TAM_HORARIO]);
void gerarRelatorio(int tipos[],
                    int combos[],
                    float arrecadacao[3],
                    int situacoes[],
                    int controle[2]);

int lerInteiro(char mensagem[]) {
    char entrada[128];
    char caractereExtra;
    int valor;
    int resultado;
    int caractere;

    while (1) {
        printf("%s", mensagem);
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            exit(EXIT_SUCCESS);
        }

        if (strchr(entrada, '\n') == NULL) {
            caractere = getchar();
            if (caractere != '\n' && caractere != EOF) {
                while (caractere != '\n' && caractere != EOF) {
                    caractere = getchar();
                }
                printf("Entrada invalida. Digite um numero inteiro.\n");
                continue;
            }
        }

        resultado = sscanf(entrada, "%d %c", &valor, &caractereExtra);
        if (resultado != 1) {
            printf("Entrada invalida. Digite um numero inteiro.\n");
        } else {
            return valor;
        }
    }
}

int lerNome(char nome[], int tamanho) {
    int i;
    int caractere;
    int nomeValido = 0;

    while (!nomeValido) {
        printf("Nome do cliente: ");

        if (fgets(nome, tamanho, stdin) == NULL) {
            nome[0] = '\0';
            printf("Fim da entrada ao ler o nome.\n");
            return 0;
        }

        i = 0;
        while (nome[i] != '\0' && nome[i] != '\n') {
            i++;
        }

        if (nome[i] == '\n') {
            nome[i] = '\0';
        } else {
            caractere = getchar();

            if (caractere != '\n' && caractere != EOF) {
                while (caractere != '\n' && caractere != EOF) {
                    caractere = getchar();
                }

                nome[0] = '\0';
                printf("Nome maior que o limite de %d caracteres. Tente novamente.\n",
                       tamanho - 1);
                continue;
            }
        }

        i = 0;
        while (nome[i] == ' ' || nome[i] == '\t') {
            i++;
        }

        if (nome[i] == '\0') {
            printf("Nome vazio. Digite o nome do cliente.\n");
        } else {
            nomeValido = 1;
        }
    }

    return 1;
}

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

int buscarBilhete(int numero, int numeros[], int quantidade) {
    int i;

    for (i = 0; i < quantidade; i++) {
        if (numeros[i] == numero) {
            return i;
        }
    }

    return -1;
}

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
                        char filmesCatalogo[NUM_FILMES][TAM_FILME],
                        char horarios[NUM_FILMES][TAM_HORARIO]) {
    int filme = filmes[indice];

    printf("\n------------- BILHETE -------------\n");
    printf("Numero: %d\n", numeros[indice]);
    printf("Cliente: %s\n", clientes[indice]);
    printf("Filme: %s\n", filmesCatalogo[filme]);
    printf("Horario: %s\n", horarios[filme]);
    printf("Assento: linha %d, coluna %d\n", linhas[indice] + 1, colunas[indice] + 1);
    printf("Ingresso: %s\n", tipos[indice] == 1 ? "Inteira" : "Meia-entrada");
    printf("Combo: %s\n", combos[indice] == 1 ? "Sim" : "Nao");
    printf("Valor total: R$ %.2f\n", valores[indice]);
    printf("Situacao: %s\n", situacoes[indice] == ATIVO ? "Ativo" : "Cancelado");
    printf("-----------------------------------\n");
}

void reservarIngresso(char assentos[NUM_FILMES][LINHAS][COLUNAS],
                      char filmesCatalogo[NUM_FILMES][TAM_FILME],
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
    char nomeCliente[TAM_NOME];
    float valorIngresso;
    float total;

    if (controle[TOTAL_REGISTROS] >= CAPACIDADE_BILHETES) {
        printf("Limite de bilhetes atingido. Nova compra indisponivel.\n");
        return;
    }

    consultarFilmes(filmesCatalogo, horarios, precos);
    filme = lerInteiro("Escolha o filme (1 a 3): ");
    if (filme < 1 || filme > NUM_FILMES) {
        printf("Filme invalido.\n");
        return;
    }
    filme--;

    exibirAssentos(assentos, filme);
    linha = lerInteiro("Escolha a linha (1 a 5): ");
    coluna = lerInteiro("Escolha a coluna (1 a 6): ");
    if (linha < 1 || linha > LINHAS || coluna < 1 || coluna > COLUNAS) {
        printf("Assento inexistente. Compra nao realizada.\n");
        return;
    }
    linha--;
    coluna--;

    if (assentos[filme][linha][coluna] == 'X') {
        printf("Assento ocupado. Escolha outro lugar.\n");
        return;
    }

    if (!lerNome(nomeCliente, TAM_NOME)) {
        printf("Compra nao realizada.\n");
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
    total = valorIngresso + (combo == 1 ? PRECO_COMBO : 0.0f);
    indice = controle[TOTAL_REGISTROS];

    numeros[indice] = controle[PROXIMO_NUMERO];
    strcpy(clientes[indice], nomeCliente);
    filmes[indice] = filme;
    linhas[indice] = linha;
    colunas[indice] = coluna;
    tipos[indice] = tipo;
    combos[indice] = combo;
    valores[indice] = total;
    situacoes[indice] = ATIVO;

    assentos[filme][linha][coluna] = 'X';
    arrecadacao[ARRECADACAO_INGRESSOS] += valorIngresso;
    if (combo == 1) {
        arrecadacao[ARRECADACAO_COMBOS] += PRECO_COMBO;
    }

    controle[TOTAL_REGISTROS]++;
    controle[PROXIMO_NUMERO]++;

    printf("\nCompra realizada com sucesso!\n");
    printf("Numero do bilhete: %d\n", numeros[indice]);
    printf("Total pago: R$ %.2f\n", total);
    printf("Filme: %s | Sessao: %s\n", filmesCatalogo[filme], horarios[filme]);
}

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
                      char filmesCatalogo[NUM_FILMES][TAM_FILME],
                      char horarios[NUM_FILMES][TAM_HORARIO]) {
    int numero;
    int indice;

    numero = lerInteiro("Informe o numero do bilhete: ");
    indice = buscarBilhete(numero, numeros, controle[TOTAL_REGISTROS]);
    if (indice == -1) {
        printf("Bilhete nao localizado.\n");
        return;
    }

    exibirDadosBilhete(indice, numeros, clientes, filmes, linhas, colunas,
                       tipos, combos, valores, situacoes, filmesCatalogo, horarios);
}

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
                    char filmesCatalogo[NUM_FILMES][TAM_FILME],
                    char horarios[NUM_FILMES][TAM_HORARIO]) {
    int numero;
    int indice;
    int confirmacao;

    numero = lerInteiro("Informe o numero do bilhete para cancelamento: ");
    indice = buscarBilhete(numero, numeros, controle[TOTAL_REGISTROS]);
    if (indice == -1) {
        printf("Bilhete nao localizado. Cancelamento nao realizado.\n");
        return;
    }

    if (situacoes[indice] == CANCELADO) {
        printf("Este bilhete ja foi cancelado anteriormente.\n");
        return;
    }

    exibirDadosBilhete(indice, numeros, clientes, filmes, linhas, colunas,
                       tipos, combos, valores, situacoes, filmesCatalogo, horarios);
    confirmacao = lerInteiro("Confirmar cancelamento? (1 - Sim; 0 - Nao): ");
    if (confirmacao != 1) {
        printf("Cancelamento nao confirmado.\n");
        return;
    }

    situacoes[indice] = CANCELADO;
    assentos[filmes[indice]][linhas[indice]][colunas[indice]] = 'D';
    arrecadacao[TOTAL_REEMBOLSOS] += valores[indice];

    printf("Compra cancelada. Assento liberado.\n");
    printf("Reembolso integral simulado: R$ %.2f\n", valores[indice]);
}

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

    for (i = 0; i < controle[TOTAL_REGISTROS]; i++) {
        if (situacoes[i] == ATIVO) {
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

    liquido = arrecadacao[ARRECADACAO_INGRESSOS]
            + arrecadacao[ARRECADACAO_COMBOS]
            - arrecadacao[TOTAL_REEMBOLSOS];

    printf("\n============= RELATORIO DE VENDAS =============\n");
    printf("Ingressos ativos vendidos: %d\n", ingressosAtivos);
    printf("Ingressos inteiros ativos: %d\n", inteirasAtivas);
    printf("Meias-entradas ativas: %d\n", meiasAtivas);
    printf("Combos ativos vendidos: %d\n", combosAtivos);
    printf("Bilhetes cancelados: %d\n", bilhetesCancelados);
    printf("Arrecadacao bruta com ingressos: R$ %.2f\n",
           arrecadacao[ARRECADACAO_INGRESSOS]);
    printf("Arrecadacao bruta com combos: R$ %.2f\n",
           arrecadacao[ARRECADACAO_COMBOS]);
    printf("Total de reembolsos: R$ %.2f\n", arrecadacao[TOTAL_REEMBOLSOS]);
    printf("Arrecadacao liquida: R$ %.2f\n", liquido);
    printf("Total de bilhetes registrados: %d\n", controle[TOTAL_REGISTROS]);
    printf("================================================\n");
}

int main(void) {
    char filmes[NUM_FILMES][TAM_FILME] = {
        "Interestelar",
        "O Auto da Compadecida",
        "Divertida Mente 2"
    };
    char horarios[NUM_FILMES][TAM_HORARIO] = {"14:00", "17:00", "20:00"};
    float precos[NUM_FILMES] = {30.0f, 25.0f, 28.0f};
    char assentos[NUM_FILMES][LINHAS][COLUNAS];
    int numeros[CAPACIDADE_BILHETES];
    char clientes[CAPACIDADE_BILHETES][TAM_NOME];
    int filmesBilhetes[CAPACIDADE_BILHETES];
    int linhasBilhetes[CAPACIDADE_BILHETES];
    int colunasBilhetes[CAPACIDADE_BILHETES];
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
                int filme = lerInteiro("Escolha o filme (1 a 3): ");
                if (filme >= 1 && filme <= NUM_FILMES) {
                    exibirAssentos(assentos, filme - 1);
                } else {
                    printf("Filme invalido.\n");
                }
                break;
            }
            case 3:
                reservarIngresso(assentos, filmes, horarios, precos, numeros,
                                 clientes, filmesBilhetes, linhasBilhetes,
                                 colunasBilhetes, tipos, combos, valores,
                                 situacoes, controle, arrecadacao);
                break;
            case 4:
                consultarBilhete(numeros, clientes, filmesBilhetes,
                                 linhasBilhetes, colunasBilhetes, tipos,
                                 combos, valores, situacoes, controle,
                                 filmes, horarios);
                break;
            case 5:
                cancelarCompra(assentos, numeros, clientes, filmesBilhetes,
                               linhasBilhetes, colunasBilhetes, tipos, combos,
                               valores, situacoes, controle, arrecadacao,
                               filmes, horarios);
                break;
            case 6:
                gerarRelatorio(tipos, combos, arrecadacao, situacoes, controle);
                break;
            case 7:
                gerarRelatorio(tipos, combos, arrecadacao, situacoes, controle);
                printf("Sistema encerrado. Obrigado!\n");
                break;
            default:
                printf("Opcao invalida. Escolha uma opcao de 1 a 7.\n");
        }
    } while (opcao != 7);

    return 0;
}
