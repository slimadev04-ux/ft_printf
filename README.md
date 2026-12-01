*Este projeto foi criado como parte do currículo da 42 por sabsilva.*

<div align="center">

# ft_printf

### Recriando a função `printf()` em C

![Linguagem](https://img.shields.io/badge/linguagem-C-blue.svg)
![42](https://img.shields.io/badge/42-ft__printf-000000?logo=42)

Uma implementação de `ft_printf()` que interpreta uma string de formato,
processa argumentos variádicos e escreve o resultado na saída padrão.

</div>

## Índice

- [Descrição](#descrição)
- [Conversões suportadas](#conversões-suportadas)
- [Instruções](#instruções)
- [Explicação do Algoritmo e das Estruturas de Dados](#explicação-do-algoritmo-e-das-estruturas-de-dados)
- [Recursos](#recursos)
- [Estrutura do projeto](#estrutura-do-projeto)

## Descrição

O objetivo deste projeto, desenvolvido como parte do currículo da **42**, é
recriar a função `printf()` da biblioteca padrão de C. A função `ft_printf()`
recebe uma string de formato e uma quantidade variável de argumentos, interpreta
os especificadores encontrados e escreve os caracteres correspondentes na saída
padrão.

O protótipo público é:

```c
int	ft_printf(const char *format, ...);
```
O solicitado foi: 

```c
int	ft_printf(const char *, ...);
```

O valor devolvido representa a quantidade de caracteres escritos, incluindo os
caracteres normais da string e os produzidos pelas conversões especificadas.

### Conversões suportadas

| Especificador | Comportamento |
|:---:|---|
| `%c` | Escreve um caractere |
| `%s` | Escreve uma string; para ponteiro nulo, escreve `(null)` |
| `%p` | Escreve um endereço em hexadecimal com o prefixo `0x`; ponteiro nulo escreve `(nil)` |
| `%d` | Escreve um inteiro decimal com sinal |
| `%i` | Escreve um inteiro decimal com sinal |
| `%u` | Escreve um inteiro decimal sem sinal |
| `%x` | Escreve um número hexadecimal com letras minúsculas |
| `%X` | Escreve um número hexadecimal com letras maiúsculas |
| `%%` | Escreve o caractere `%` |

## Instruções

### Compilar

Para compilar executo:

```sh
make 
```

O Makefile cria a biblioteca estática `libftprintf.a` dentro de `ft_printf/`.

Para limpar os arquivos gerados:

```sh
make clean
```

Para remover os ficheiros objetos e a biblioteca:

```sh
make fclean
```

Recompilar: 

```sh
make re
```

### Utilizar

Para utilizar a função no meu programa, inclui o cabeçalho:

```c
#include "ft_printf.h"

int	main(void)
{
	ft_printf("Olá, %s! Você tem %d mensagens.\n", "Sabrina", 42);
	return (0);
}
```

Compile a partir da raiz do repositório, incluindo o caminho do cabeçalho e da
biblioteca:

```sh
cc -Wall -Wextra -Werror -Ift_printf main.c \
	ft_printf/libftprintf.a -o exemplo
```

## Explicação do Algoritmo e das Estruturas de Dados

### Percurso e interpretação do formato

A função `ft_printf()` percorre a string de formato da esquerda para a direita
com o índice `i`. Quando o caractere atual não inicia uma conversão, escreve esse
caractere com `write()` e avança uma posição. Quando encontra `%` seguido de
outro caractere, envia o caractere seguinte para `print_conversion()` e avança
duas posições. Assim, cada parte da string é processada uma única vez, sem
precisar criar uma cópia formatada ou armazenar a saída inteira em memória.

`print_conversion()` escolhe a rotina de impressão de acordo com o
especificador. Antes de ler cada argumento, usa `va_arg()` com o tipo esperado
pela conversão: por exemplo, `int` para `%d` e `%i`, `char *` para `%s` e
`unsigned int` para `%u`, `%x` e `%X`. Essa correspondência é necessária porque
os argumentos variádicos não carregam informação de tipo que a função possa
consultar em execução.

### Gestão dos argumentos variádicos

`va_list` representa o estado de leitura da sequência de argumentos recebida
por `ft_printf()`. `va_start()` inicializa esse estado; cada chamada a
`va_arg()` obtém o argumento seguinte e avança a posição de leitura; por fim,
`va_end()` encerra o seu uso.

`print_conversion()` recebe um ponteiro para `va_list` para consumir
diretamente a mesma sequência iniciada por `ft_printf()`. Desse modo, depois de
tratar uma conversão, a próxima chamada a `va_arg()` continua no argumento
seguinte, em vez de ler uma cópia independente do estado.

### Conversões numéricas e recursividade

As rotinas numéricas convertem os valores sem criar strings temporárias:

- Para inteiros decimais, `ft_putnbr_fd()` divide o valor por 10. A chamada
  a recursividadw processa primeiro os algarismos mais significativos; ao retornar,
  escreve o último algarismo de cada nível. Para números negativos, escreve `-`
  e trabalha com o valor positivo armazenado em `long`, o que também permite
  tratar o menor valor de `int`.
- Para valores sem sinal, `ft_unsigned_fd()` aplica a mesma estratégia em base
  10. A divisão sucessiva separa os algarismos e a ordem de retorno da
  recursividade os escreve da esquerda para a direita.
- Para `%x` e `%X`, `ft_unsignedhexa()` divide por 16 e usa o resto como índice
  na tabela de dígitos hexadecimais. A tabela escolhida depende de `%x` ou `%X`.
- Para `%p`, `ft_putptr_fd()` escreve o prefixo `0x`, converte o endereço para
  `unsigned long` e delega os dígitos a `ft_unsignedlonghexa_fd()`, que também
  divide por 16 recursivamente. Um ponteiro nulo é tratado separadamente e
  escrito como `(nil)`.

As rotinas auxiliares devolvem a quantidade de caracteres que escrevem.
`ft_printf()` soma esses valores ao contador `count`; isso permite devolver a
contagem total sem percorrer novamente o texto produzido.

### Estruturas de dados e decisões

A estrutura principal é `va_list`, necessária para acessar de forma ordenada
os argumentos variádicos. Os índices e contadores (`i` e `count`) são variáveis
inteiras simples: um acompanha a leitura do formato e o outro contabiliza a
saída.

Não é usada uma lista, vetor de conversões ou buffer de resultado. O formato é
processado em fluxo, caractere a caractere, e cada valor é escrito assim que é
convertido. Essa escolha mantém o uso de memória baixo e evita alocação
dinâmica para montar uma string intermediária. A recursividade nas conversões
numéricas foi escolhida para escrever os algarismos na ordem correta sem
precisar inverter uma sequência de restos ou reservar um buffer temporário.

## Recursos

- Enunciado oficial do projeto **ft_printf** da 42 (`en.subject.pdf`).
- Documentação da linguagem C e da biblioteca padrão.
- Documentação de `<stdarg.h>` para `va_list`, `va_start`, `va_arg` e `va_end`.
- Manual da chamada de sistema `write()`.
- Comportamento da função `printf()` da biblioteca padrão, utilizado como
  referência para as conversões.
- **Inteligência Artificial (ChatGPT/Claude):** utilizada como ferramenta de apoio
  para esclarecer conceitos de C e funções variádicas, discutir decisões de
  implementação.
- **Vibe Coding:** utilizado como apoio à organização e estruturação do projeto, ajudando a planear a distribuição dos ficheiros, a organização das funções e a estrutura geral do código.

## Estrutura do projeto

```text
ft_printf/
├── ft_printf.c
├── ft_printf.h
├── ft_putchar_fd.c
├── ft_putnbr_fd.c
├── ft_putptr_fd.c
├── ft_putstr_fd.c
├── ft_unsigned_fd.c
├── ft_unsignedhexa_fd.c
├── Makefile
└── README.md
```

## Autora

**sabsilva** — estudante da 42.
