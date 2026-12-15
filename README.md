# Exercícios em C

Programas que fiz para praticar a linguagem C durante o 1º ano de Sistemas de Informação na UNIFEI.

## Programas

| Arquivo | O que faz |
|---|---|
| `calculadora.c` | Calculadora de terminal com 7 operações: soma, subtração, multiplicação, divisão, potência, raiz quadrada e fatorial. Trata divisão por zero e operador inválido |
| `sistema.c` | Cadastro de produtos (nome, preço, quantidade e ID) com menu para cadastrar, buscar por ID e listar. Os dados são salvos em `produtos.txt` ao sair e carregados na próxima execução |

## Como compilar e rodar

Precisa do `gcc` instalado.

```bash
gcc sistema.c -o sistema
./sistema
```

A calculadora usa `math.h`, então compile com `-lm`:

```bash
gcc calculadora.c -o calculadora -lm
./calculadora
```

## O que pratiquei

- Funções e passagem de parâmetros por ponteiro
- `struct` e `typedef`
- Alocação dinâmica de memória (`malloc` e `realloc`)
- Leitura e escrita de arquivos de texto
- Menus com `switch` e `do while`
- Biblioteca `math.h` (`pow` e `sqrt`)
- Validação de entrada

## Autor

Gustavo Eduardo Ribeiro — [LinkedIn](https://www.linkedin.com/in/gustavo-eduardo-ribeiro)
