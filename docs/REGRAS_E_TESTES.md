# Regras, restrições e plano de testes — Sistema de Bilheteria

## 1. Objetivo deste documento

Este documento transforma as orientações do arquivo **Projeto Prático – Bases Computação 1 – Algoritmos** em regras de implementação e em um roteiro de validação. A implementação deve ser conferida com o enunciado original antes da entrega.

## 2. Restrições obrigatórias do professor

Conforme as páginas 1 e 5 do enunciado:

- A linguagem deve ser C; não utilizar outra linguagem na implementação.
- Não declarar nem manipular ponteiros explicitamente.
- Não utilizar alocação dinâmica: `malloc`, `calloc`, `realloc` ou `free`.
- Não utilizar `struct`.
- Não utilizar listas encadeadas ou outras estruturas não abordadas na atividade.
- Não inserir comentários no código-fonte da versão de entrega.
- É permitido utilizar `scanf` convencional.
- É permitido passar vetores e matrizes como parâmetros de funções.
- Os registros podem permanecer em memória durante a execução; arquivos não são obrigatórios.

### 2.1 Exemplos de código proibido

```c
int *ponteiro;
ponteiro = &numero;
```

```c
int *dados = malloc(10 * sizeof(int));
```

```c
struct Bilhete {
    int numero;
    float valor;
};
```

```c
struct No {
    int valor;
    struct No *proximo;
};
```

### 2.2 Alternativas permitidas

```c
int numeros[150];
float valores[150];
char clientes[150][50];
```

Os vetores paralelos usam o mesmo índice para representar um registro. Por exemplo, `numeros[2]`, `clientes[2]` e `valores[2]` pertencem ao mesmo bilhete.

```c
void exibirVetor(int dados[], int tamanho) {
    int i;
    for (i = 0; i < tamanho; i++) {
        printf("%d ", dados[i]);
    }
}
```

A passagem de vetor/matriz como parâmetro é expressamente permitida pelo enunciado, ainda que a linguagem C tenha regras internas de conversão de arrays em endereços.

## 3. Requisitos funcionais que precisam ser atendidos

| ID | Requisito | Regra para considerar atendido |
|---|---|---|
| RF01 | Menu principal | Exibir as sete opções e continuar até a opção 7 |
| RF02 | Consulta de filmes | Exibir pelo menos três filmes, cada um com uma sessão, horário e preço |
| RF03 | Matriz de assentos | Cada filme tem matriz própria com pelo menos 5 linhas e 6 colunas |
| RF04 | Estado dos assentos | `D` significa disponível e `X` ocupado |
| RF05 | Reserva | Selecionar filme, linha e coluna; validar existência e disponibilidade |
| RF06 | Dados do cliente | Solicitar nome em string |
| RF07 | Tipo de ingresso | Permitir inteira e meia; meia custa 50% da inteira |
| RF08 | Combo | Permitir combo opcional com preço integral |
| RF09 | Bilhete | Gerar número único e guardar os dados necessários |
| RF10 | Consulta | Consultar bilhete pelo número e apresentar todos os campos exigidos |
| RF11 | Cancelamento | Confirmar antes de cancelar, impedir cancelamento duplicado e liberar assento |
| RF12 | Reembolso | Reembolsar integralmente ingresso e combo, se comprado |
| RF13 | Relatório | Mostrar quantidades ativas, cancelados, valores brutos, reembolsos e líquido |
| RF14 | Encerramento | Exibir relatório final e mensagem de encerramento |

## 4. Requisitos técnicos e de organização

- Modularizar o sistema em funções específicas.
- Utilizar funções com retorno e procedimentos `void`.
- Priorizar variáveis locais e justificar o uso de variáveis globais, caso existam.
- Passar dados entre funções por parâmetros.
- Utilizar vetores unidimensionais para dados dos bilhetes.
- Utilizar matrizes para assentos.
- Utilizar strings para nomes e títulos.
- Utilizar `if/else`, `switch/case` e estruturas de repetição.
- Tratar entradas inválidas.
- Compilar e executar sem erros que comprometam o funcionamento.
- Utilizar nomes significativos e indentação consistente.

## 5. Decisões de implementação desta versão

- Três filmes de exemplo, cada um com uma sessão.
- Cada sessão possui uma matriz independente de 5 × 6.
- `D` representa assento disponível e `X` representa assento ocupado.
- Capacidade fixa de 150 bilhetes; ao atingir o limite, novas compras são bloqueadas.
- Os dados de cada bilhete ficam em vetores paralelos de mesmo índice.
- O número do primeiro bilhete é 1001 e aumenta somente após uma compra válida. Cancelamentos não reutilizam números.
- Combo de exemplo: R$ 12,00. A equipe pode alterar esse valor.
- Preços dos filmes são valores demonstrativos e podem ser ajustados pela equipe.
- A arrecadação bruta é acumulada no momento da compra. O reembolso é acumulado no cancelamento. O líquido é bruto de ingressos + bruto de combos − reembolsos.
- As quantidades de ingressos e combos no relatório consideram somente bilhetes ativos; cancelamentos contam o histórico.
- Os dados existem somente durante a execução, conforme permitido pelo enunciado.

## 6. Roteiro de testes

Marque cada caso após executar manualmente no programa. Os resultados esperados são critérios de validação, não uma declaração de que todos os testes de uso já foram realizados.

| ID | Cenário | Resultado esperado |
|---|---|---|
| T01 | Iniciar o programa | Menu com opções 1 a 7 |
| T02 | Escolher opção 1 | Três filmes, horários e preços |
| T03 | Escolher opção 2 e filme válido | Matriz 5 × 6 com 30 letras `D` inicialmente |
| T04 | Escolher filme inexistente | Mensagem de filme inválido; nenhuma alteração |
| T05 | Reservar assento válido | Bilhete gerado e assento alterado de `D` para `X` |
| T06 | Reservar assento já ocupado | Compra recusada; dados anteriores preservados |
| T07 | Informar linha fora de 1–5 ou coluna fora de 1–6 | Compra recusada |
| T08 | Escolher tipo de ingresso diferente de 1 ou 2 | Compra recusada |
| T09 | Escolher combo 0 | Total sem acréscimo de combo |
| T10 | Escolher combo 1 | Total inclui preço integral do combo |
| T11 | Comprar meia-entrada | Preço do ingresso igual a 50% da inteira |
| T12 | Consultar bilhete existente | Todos os dados e situação apresentados |
| T13 | Consultar número inexistente | Mensagem de bilhete não localizado |
| T14 | Cancelar bilhete ativo e confirmar | Situação cancelada, assento volta a `D`, reembolso integral |
| T15 | Cancelar o mesmo bilhete novamente | Operação recusada |
| T16 | Cancelar e não confirmar | Bilhete continua ativo e assento continua `X` |
| T17 | Consultar relatório | Quantidades ativas e canceladas coerentes; bruto, reembolso e líquido corretos |
| T18 | Sair do sistema | Relatório final e mensagem de encerramento |
| T19 | Informar texto em campo numérico | Programa solicita novamente um número |
| T20 | Atingir 150 registros | Nova compra bloqueada sem sobrescrever registros |

## 7. Conferência dos cálculos

Exemplo de compra:
- Ingresso inteiro: R$ 30,00.
- Meia-entrada: R$ 15,00.
- Combo: R$ 12,00.
- Inteira com combo: R$ 42,00.
- Meia com combo: R$ 27,00.

Exemplo de relatório com os preços cadastrados no código:
- Uma inteira do filme 1 com combo: R$ 42,00.
- Uma meia do filme 2 sem combo: R$ 12,50.
- Cancelamento da primeira compra: reembolso de R$ 42,00.
- Bruto de ingressos: R$ 42,50.
- Bruto de combos: R$ 12,00.
- Reembolsos: R$ 42,00.
- Líquido: R$ 12,50.
- Ingressos ativos: 1; meias ativas: 1; combos ativos: 0; cancelados: 1.

## 8. Pontos que a equipe deve revisar antes da entrega

1. Confirmar com o grupo os nomes, horários e preços definitivos dos filmes.
2. Confirmar o preço do combo.
3. Testar todos os cenários da seção 6.
4. Conferir se a versão de entrega (`main.c`) não contém comentários.
5. Compilar no ambiente que será utilizado na apresentação.
6. Garantir que todos os integrantes saibam explicar as funções, os vetores paralelos e as matrizes.

## 9. Critério de conclusão

O projeto só deve ser considerado validado pela equipe depois que os testes forem executados e os resultados observados forem registrados. A compilação bem-sucedida, sozinha, não comprova o atendimento de todos os requisitos funcionais.
