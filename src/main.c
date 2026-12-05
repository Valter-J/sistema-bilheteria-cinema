
#include <stdio.h>

void inicializarSistema(void);
void inicializarAssentos(void);
void inicializarContadores(void);

void exibirMenu(void);
int obterOpcaoMenu(void);

void consultarFilmes(void);
void exibirDadosFilme(void);

void visualizarAssentos(void);
void selecionarFilme(void);
void exibirMatrizAssentos(void);

void reservarIngresso(void);
void solicitarAssento(void);
void validarAssento(void);
void solicitarNomeCliente(void);
void selecionarTipoIngresso(void);
void selecionarCombo(void);
void calcularValorCompra(void);
void gerarNumeroBilhete(void);
void registrarBilhete(void);
void atualizarMatrizAssentos(void);
void atualizarEstatisticas(void);

void consultarBilhete(void);
void solicitarNumeroBilhete(void);
void localizarBilhete(void);
void exibirBilhete(void);

void cancelarCompra(void);
void verificarSituacaoBilhete(void);
void confirmarCancelamento(void);
void processarReembolso(void);
void atualizarSituacaoBilhete(void);
void liberarAssento(void);

void gerarRelatorio(void);
void calcularEstatisticas(void);
void exibirRelatorio(void);

void encerrarSistema(void);


int main(void) {

    int opcao;

    inicializarSistema();

    do {

        exibirMenu();

        opcao = obterOpcaoMenu();

        switch (opcao) {

            case 1:
                consultarFilmes();
                break;

            case 2:
                visualizarAssentos();
                break;

            case 3:
                reservarIngresso();
                break;

            case 4:
                consultarBilhete();
                break;

            case 5:
                cancelarCompra();
                break;

            case 6:
                gerarRelatorio();
                break;

            case 7:
                gerarRelatorio();
                encerrarSistema();
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 7);

    return 0;
}


void inicializarSistema(void) {

    inicializarAssentos();
    inicializarContadores();

}

void inicializarAssentos(void) {

    printf("Inicializando assentos...\n");

}

void inicializarContadores(void) {

    printf("Inicializando contadores...\n");

}


void exibirMenu(void) {

    printf("\n===== SISTEMA DE BILHETERIA =====\n");
    printf("1 - Consultar filmes\n");
    printf("2 - Visualizar assentos\n");
    printf("3 - Reservar ingresso\n");
    printf("4 - Consultar bilhete\n");
    printf("5 - Cancelar compra\n");
    printf("6 - Relatorio de vendas\n");
    printf("7 - Sair\n");

}

int obterOpcaoMenu(void) {

    int opcao;

    printf("\nEscolha uma opcao: ");
    scanf("%d", &opcao);

    return opcao;

}


void consultarFilmes(void) {

    exibirDadosFilme();

}

void exibirDadosFilme(void) {

    printf("\nExibindo filmes...\n");

}


void visualizarAssentos(void) {

    selecionarFilme();
    exibirMatrizAssentos();

}

void selecionarFilme(void) {

    printf("\nSelecionando filme...\n");

}

void exibirMatrizAssentos(void) {

    printf("\nExibindo matriz de assentos...\n");

}


void reservarIngresso(void) {

    selecionarFilme();
    exibirMatrizAssentos();
    solicitarAssento();
    validarAssento();
    solicitarNomeCliente();
    selecionarTipoIngresso();
    selecionarCombo();
    calcularValorCompra();
    gerarNumeroBilhete();
    registrarBilhete();

}

void solicitarAssento(void) {

    printf("\nSolicitando assento...\n");

}

void validarAssento(void) {

    printf("\nValidando assento...\n");

}

void solicitarNomeCliente(void) {

    printf("\nSolicitando nome do cliente...\n");

}

void selecionarTipoIngresso(void) {

    printf("\nSelecionando tipo de ingresso...\n");

}

void selecionarCombo(void) {

    printf("\nSelecionando combo...\n");

}

void calcularValorCompra(void) {

    printf("\nCalculando valor da compra...\n");

}

void gerarNumeroBilhete(void) {

    printf("\nGerando numero do bilhete...\n");

}

void registrarBilhete(void) {

    atualizarMatrizAssentos();
    atualizarEstatisticas();

    printf("\nRegistrando bilhete...\n");

}

void atualizarMatrizAssentos(void) {

    printf("\nAtualizando assentos...\n");

}

void atualizarEstatisticas(void) {

    printf("\nAtualizando estatisticas...\n");

}


void consultarBilhete(void) {

    solicitarNumeroBilhete();
    localizarBilhete();
    exibirBilhete();

}

void solicitarNumeroBilhete(void) {

    printf("\nSolicitando numero do bilhete...\n");

}

void localizarBilhete(void) {

    printf("\nLocalizando bilhete...\n");

}

void exibirBilhete(void) {

    printf("\nExibindo bilhete...\n");

}


void cancelarCompra(void) {

    solicitarNumeroBilhete();
    localizarBilhete();
    verificarSituacaoBilhete();
    exibirBilhete();
    confirmarCancelamento();
    processarReembolso();

}

void verificarSituacaoBilhete(void) {

    printf("\nVerificando situacao do bilhete...\n");

}

void confirmarCancelamento(void) {

    printf("\nConfirmando cancelamento...\n");

}

void processarReembolso(void) {

    atualizarSituacaoBilhete();
    liberarAssento();
    atualizarEstatisticas();

    printf("\nProcessando reembolso...\n");

}

void atualizarSituacaoBilhete(void) {

    printf("\nAtualizando situacao do bilhete...\n");

}

void liberarAssento(void) {

    printf("\nLiberando assento...\n");

}


void gerarRelatorio(void) {

    calcularEstatisticas();
    exibirRelatorio();

}

void calcularEstatisticas(void) {

    printf("\nCalculando estatisticas...\n");

}

void exibirRelatorio(void) {

    printf("\nExibindo relatorio...\n");

}


void encerrarSistema(void) {

    printf("\nSistema encerrado!\n");

}
