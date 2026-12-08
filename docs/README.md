# Sistema de Bilheteria de Cinema — Bases Computação 1

Projeto prático desenvolvido em linguagem C para a disciplina Bases Computação 1 — Algoritmos.

## 1. Objetivo

Implementar um sistema de bilheteria de cinema com consulta de filmes, visualização de assentos, reserva e compra de ingressos, consulta de bilhetes, cancelamento com reembolso simulado e relatório de vendas.

## 2. Arquivos do projeto

- `main.c`: implementação limpa, sem comentários, destinada à entrega conforme a restrição do enunciado.
- `main_comentado.c`: cópia didática da implementação, com comentários explicativos. **Não utilizar esta versão como arquivo de entrega**, pois o enunciado proíbe comentários no código-fonte.
- `REGRAS_E_TESTES.md`: restrições extraídas do enunciado, requisitos e roteiro de testes.

## 3. Restrições respeitadas no código

- Linguagem C.
- Sem declaração ou manipulação explícita de ponteiros.
- Sem `malloc`, `calloc`, `realloc` ou `free`.
- Sem `struct` e listas encadeadas.
- Sem comentários em `main.c`.
- Vetores e matrizes de tamanho fixo.
- Passagem de vetores e matrizes como parâmetros, permitida pelo enunciado.
- Dados mantidos em memória durante a execução.

O uso de `scanf` convencional e a passagem de arrays como parâmetros estão autorizados expressamente na página 5 do enunciado.

## 4. Organização dos dados

### 4.1. Filmes e sessões

O programa contém três filmes de exemplo, cada um associado a um horário e preço. Esses dados estão declarados no início de `main()` e podem ser alterados pela equipe.

### 4.2. Matrizes de assentos

A matriz possui três dimensões:

```c
char assentos[NUM_FILMES][LINHAS][COLUNAS];
```

- Primeira dimensão: filme/sessão.
- Segunda dimensão: linha do assento.
- Terceira dimensão: coluna do assento.
- `D`: disponível.
- `X`: ocupado.

Cada filme possui sua própria matriz 5 × 6, totalizando 30 assentos por sessão.

### 4.3. Vetores paralelos de bilhetes

Não se utiliza `struct`. Os dados são armazenados em vetores de mesmo tamanho e relacionados pelo mesmo índice:

- `numeros`: número único do bilhete.
- `clientes`: nome do cliente.
- `filmesBilhetes`: índice do filme.
- `linhas` e `colunas`: assento reservado.
- `tipos`: 1 para inteira e 2 para meia.
- `combos`: 1 para sim e 0 para não.
- `valores`: total pago.
- `situacoes`: 1 ativo e 0 cancelado.

`controle[0]` guarda a quantidade de registros utilizados e `controle[1]` guarda o próximo número de bilhete. O número não é reutilizado após cancelamentos.

`arrecadacao[0]` acumula vendas de ingressos, `arrecadacao[1]` acumula vendas de combos e `arrecadacao[2]` acumula reembolsos.

## 5. Funções implementadas

| Função | Responsabilidade |
|---|---|
| `lerInteiro` | Ler um número inteiro e repetir quando a entrada não for numérica |
| `lerNome` | Ler o nome completo do cliente |
| `inicializarAssentos` | Preencher as matrizes com `D` |
| `exibirMenu` | Mostrar as sete opções |
| `consultarFilmes` | Mostrar filmes, horários e preços |
| `exibirAssentos` | Mostrar a matriz da sessão selecionada |
| `buscarBilhete` | Localizar bilhete pelo número |
| `exibirDadosBilhete` | Apresentar os dados de um bilhete |
| `reservarIngresso` | Validar e registrar a compra |
| `consultarBilhete` | Consultar um bilhete |
| `cancelarCompra` | Cancelar bilhete ativo, liberar assento e acumular reembolso |
| `gerarRelatorio` | Calcular quantidades e apresentar valores |
| `main` | Inicializar dados e coordenar o menu |

## 6. Fluxograma da função principal

```mermaid
flowchart TD
    A([Início]) --> B[Declarar filmes, preços, vetores e matrizes]
    B --> C[inicializarAssentos]
    C --> D[exibirMenu]
    D --> E[lerInteiro: opção]
    E --> F{Qual opção?}
    F -->|1| G[consultarFilmes]
    F -->|2| H[Selecionar filme e exibirAssentos]
    F -->|3| I[reservarIngresso]
    F -->|4| J[consultarBilhete]
    F -->|5| K[cancelarCompra]
    F -->|6| L[gerarRelatorio]
    F -->|7| M[gerarRelatorio final]
    F -->|Outra| N[Informar opção inválida]
    G --> O{Opção é 7?}
    H --> O
    I --> O
    J --> O
    K --> O
    L --> O
    N --> O
    O -->|Não| D
    O -->|Sim| P[Mensagem de encerramento]
    M --> P
    P --> Q([Fim])
```

## 7. Fluxograma da reserva

```mermaid
flowchart TD
    A([Início da reserva]) --> B{Há espaço no vetor de bilhetes?}
    B -->|Não| C[Informar limite atingido]
    B -->|Sim| D[Mostrar filmes]
    D --> E[Selecionar filme]
    E --> F{Filme válido?}
    F -->|Não| G[Informar erro]
    F -->|Sim| H[Exibir matriz de assentos]
    H --> I[Informar linha e coluna]
    I --> J{Assento existe?}
    J -->|Não| G
    J -->|Sim| K{Assento está D?}
    K -->|Não| L[Informar assento ocupado]
    K -->|Sim| M[Ler nome do cliente]
    M --> N[Escolher inteira ou meia]
    N --> O{Tipo válido?}
    O -->|Não| G
    O -->|Sim| P[Escolher combo]
    P --> R{Combo válido?}
    R -->|Não| G
    R -->|Sim| S[Calcular total]
    S --> T[Registrar dados nos vetores]
    T --> U[Alterar assento para X]
    U --> V[Atualizar arrecadação e número]
    V --> W([Fim])
    C --> W
    G --> W
    L --> W
```

## 8. Fluxograma de consulta e cancelamento

```mermaid
flowchart TD
    A([Início]) --> B[Ler número do bilhete]
    B --> C[buscarBilhete]
    C --> D{Bilhete encontrado?}
    D -->|Não| E[Informar não localizado]
    D -->|Sim| F{Operação é consulta?}
    F -->|Sim| G[exibirDadosBilhete]
    F -->|Não| H{Bilhete está ativo?}
    H -->|Não| I[Informar que já foi cancelado]
    H -->|Sim| J[Exibir dados e solicitar confirmação]
    J --> K{Confirmou?}
    K -->|Não| L[Manter compra ativa]
    K -->|Sim| M[Marcar como cancelado]
    M --> N[Devolver assento para D]
    N --> O[Acumular reembolso integral]
    E --> P([Fim])
    G --> P
    I --> P
    L --> P
    O --> P
```

## 9. Relatório e regras de cálculo

- Quantidade de ingressos, inteiras, meias e combos: considera somente bilhetes ativos.
- Quantidade de cancelamentos: considera todos os bilhetes marcados como cancelados.
- Arrecadação bruta: soma das vendas realizadas, antes dos reembolsos.
- Reembolsos: soma dos valores integrais devolvidos.
- Arrecadação líquida: ingressos brutos + combos brutos − reembolsos.

## 10. Como compilar e executar

Com GCC:

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o bilheteria
```

No Windows com MinGW:

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o bilheteria.exe
bilheteria.exe
```

No Linux:

```bash
./bilheteria
```

## 11. Situação da validação

A compilação deve ser realizada com os comandos acima. A compilação e um teste automatizado de fluxo principal foram executados nesta preparação. A equipe ainda precisa executar o roteiro completo de `REGRAS_E_TESTES.md`, especialmente os casos de assento ocupado, cancelamento duplicado, entradas inválidas e limite de capacidade.

**Importante:** esta é uma implementação inicial completa para validação. Antes da entrega, a equipe deve executar os testes, confirmar os preços e horários escolhidos e revisar se todos os integrantes conseguem explicar a lógica.
