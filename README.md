# Sistema de Bilheteria de Cinema

Projeto acadêmico em C para a disciplina **Bases da Computação 1 – Algoritmos**. O programa simula operações básicas de uma bilheteria e aplica os conceitos de programação estudados na disciplina.

## Objetivo

Consultar filmes e assentos, registrar compras, consultar e cancelar bilhetes e acompanhar os valores de vendas e reembolsos durante a execução do programa.

## Funcionalidades

- Exibir três filmes com sessão, horário e preços de ingresso.
- Mostrar a disponibilidade dos assentos de cada filme.
- Reservar um assento e comprar ingresso inteiro ou meia-entrada.
- Adicionar um combo opcional à compra.
- Gerar números de bilhete únicos a partir de 1001.
- Consultar bilhetes pelo número.
- Cancelar uma compra mediante confirmação, liberar o assento e registrar o reembolso.
- Exibir relatórios de vendas e um relatório final ao encerrar.
- Validar opções, limites de assento, ocupação e dados de entrada.

Os dados ficam na memória durante a execução. O programa não grava compras em arquivos; ao encerrá-lo, os registros deixam de estar disponíveis.

## Conceitos de programação utilizados

- **Funções e procedimentos:** cada função organiza uma tarefa, como exibir o menu, inicializar assentos, registrar uma compra, localizar um bilhete ou gerar o relatório. Funções que retornam um resultado usam `return`; procedimentos, como `exibirMenu()`, são declarados com `void`.
- **Parâmetros e argumentos:** as funções recebem os dados de que precisam. Por exemplo, `exibirAssentos()` recebe a matriz de assentos e o índice do filme; na chamada, os valores fornecidos são os argumentos.
- **Escopo de variáveis:** dados usados somente em uma operação são declarados localmente. Em `main()`, os vetores e matrizes que representam o estado do sistema permanecem disponíveis durante a execução e são passados às funções que os utilizam. Constantes de dimensões e índices são definidas com `#define`.
- **Vetores:** vetores paralelos armazenam os dados dos bilhetes. O mesmo índice identifica o número, cliente, filme, assento, tipo, combo, valor e situação de um registro. Outros vetores guardam títulos, horários e preços.
- **Matrizes:** `assentos[NUM_FILMES][LINHAS][COLUNAS]` controla os lugares de cada filme. Cada posição contém `D` (disponível) ou `X` (ocupado).
- **Strings:** vetores de caracteres armazenam nomes de clientes, títulos de filmes, horários e textos. A leitura do nome utiliza um vetor com capacidade fixa.
- **Condicionais e repetição:** `if/else` valida entradas e situações de compra; `switch/case` direciona as opções do menu; laços inicializam e percorrem assentos e bilhetes. O menu repete até a opção de saída.

## Estrutura do repositório

```text
.
├── .gitignore
├── LICENSE
├── README.md
├── docs/
│   ├── Diretrizes_Implementacao_Sistema_Bilheteria.md
│   └── REGRAS_E_TESTES.md
└── src/
    ├── main.c
    └── main_comentado.c
```

- `src/main.c` é a implementação principal e o arquivo a compilar para executar o sistema.
- `src/main_comentado.c` é uma cópia didática auxiliar. Não é o arquivo oficial de entrega; confira a regra do professor antes de incluir essa cópia na submissão.
- `docs/REGRAS_E_TESTES.md` reúne as regras de referência e um roteiro de testes. O enunciado original do professor continua sendo a autoridade final.
- `docs/Diretrizes_Implementacao_Sistema_Bilheteria.md` registra diretrizes de implementação do projeto.
- `LICENSE` contém a licença do repositório.

## Requisitos

É necessário ter um compilador C com suporte a C11, como o GCC.

## Compilação e execução

Na raiz do repositório, compile com:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow src/main.c -o bilheteria
```

No Linux ou macOS, execute com:

```sh
./bilheteria
```

No Windows com MinGW, compile para um executável Windows:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow src/main.c -o bilheteria.exe
```

Em seguida, execute:

```powershell
.\bilheteria.exe
```

## Integrantes

O repositório identifica **Valter J. P. Silva** como titular dos direitos autorais em `LICENSE`. Os nomes dos demais integrantes não estão registrados nos arquivos disponíveis; devem ser acrescentados pelo grupo, se aplicável.

## Restrições acadêmicas

A implementação principal usa C, vetores, matrizes, strings e funções. Não utiliza `struct`, listas encadeadas ou alocação dinâmica. O uso de `&` nas chamadas convencionais de leitura da biblioteca padrão não corresponde a uma declaração explícita de ponteiro. Verifique o enunciado original para confirmar todas as condições de entrega.
