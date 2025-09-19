# Analisador Léxico para C Simplificado

Este projeto é uma implementação de um analisador léxico para uma versão simplificada da linguagem C, desenvolvido como parte da disciplina de Linguagens Formais e Autômatos.

O programa é capaz de ler um arquivo de código-fonte, identificar uma série de tokens pré-definidos (palavras-chave, identificadores, números, operadores, etc.) e gerar um arquivo de saída contendo a sequência de tokens encontrados. A lógica de reconhecimento é baseada em um Autômato Finito Determinístico (DFA) cuja tabela de transições é carregada a partir de um arquivo `.csv`.

## 🏛️ Estrutura do Projeto

O código-fonte foi modularizado para separar as responsabilidades, facilitando o entendimento e a manutenção. A estrutura é a seguinte:

- **`main.c`**: O ponto de entrada do programa. É responsável por processar os argumentos da linha de comando (nomes dos arquivos) e orquestrar a chamada das funções principais de carregamento e análise.

- **`automato.h`**: O arquivo de cabeçalho central. Ele define a "interface pública" do analisador, declarando as estruturas de dados compartilhadas e os protótipos das funções principais que são implementadas nos outros módulos.

- **`matriz.c`**: Este módulo é o cérebro por trás da preparação do autômato. Sua principal responsabilidade é ler e interpretar o arquivo `tabela.csv`, populando as estruturas de dados em memória (a matriz de transição, a lista de estados, o alfabeto, etc.).

- **`analisador.c`**: Contém a lógica principal do analisador léxico. Ele lê o arquivo de código-fonte de entrada caractere por caractere, simula o comportamento do autômato (usando os dados carregados pelo `matriz.c`) e escreve os tokens identificados no arquivo de saída.

- **`Makefile`**: Arquivo de automação de compilação. Permite compilar, executar e limpar o projeto de forma simples e eficiente.

## 🛠️ Como Compilar e Executar

Para interagir com o projeto, utilize os comandos `make` no seu terminal, dentro da pasta do projeto.

### Compilar o Programa
Para compilar todos os arquivos fonte e gerar o executável chamado `prog`:
```bash
make
```

### Executar o Analisador
Para compilar (se necessário) e executar o analisador, use o comando `run`. Ele irá gerar o arquivo `saida.txt` automaticamente.
```bash
make run
```
*Observação: O `Makefile` está configurado para usar os arquivos `tabela.csv` e `entrada.txt` como padrão durante a execução.*

### Limpar os Arquivos Gerados
Para remover o executável (`prog`), os arquivos objeto (`*.o`) e o arquivo de saída (`saida.txt`):
```bash
make clean
```

## 📜 Especificação dos Tokens

O analisador reconhece os seguintes tokens, conforme especificado na tabela de transição:

| Token | Código | Descrição |
| :--- | :---: | :--- |
| Variável/Identificador | 1 | Palavras que não são reservadas. |
| Numeral | 2 | Números reais, positivos ou negativos. |
| Comentário | 3 | Sequências entre `/*` e `*/`. |
| Tipo de Dado | 4 | `char`, `double`, `float`, `int`, `void`. |
| Decisão | 5 | `if`, `else`, `case`. |
| Laço | 6 | `for`, `while`, `do`. |
| Operador | 7 | `+`, `-`, `*`, `/`, `<`, `>`, `=`, `==`, `!=`. |
| Retorno | 8 | `return`. |
| Início de Escopo | 9 | `{`. |
| Fim de Escopo | 10 | `}`. |
| Início de Expressão | 11 | `(`. |
| Fim de Expressão | 12 | `)`. |
| Token Inválido | -1 | Sequência de caracteres não reconhecida. |
