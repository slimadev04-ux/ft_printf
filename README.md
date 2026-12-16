# ft_printf

<p align="center">
  <img src="https://img.shields.io/badge/42-ft__printf-000000?logo=42&logoColor=white" alt="42 ft_printf">
  <img src="https://img.shields.io/badge/Linguagem-C-blue.svg" alt="Linguagem C">
  <img src="https://img.shields.io/badge/Estado-Concluído-success.svg" alt="Estado Concluído">
</p>

<p align="center">
  <strong>Recriação da função printf() da biblioteca padrão de C</strong>
</p>

<p align="center">
  Implementação própria de <code>printf()</code> em C, desenvolvida no âmbito do currículo da 42.
</p>

---

## 📖 Sobre o Projeto

O projeto **ft_printf** consiste em recriar o comportamento da função `printf()` da biblioteca padrão de C.

O objetivo é desenvolver uma função capaz de interpretar strings de formatação, processar um número variável de argumentos e apresentar os resultados correspondentes na saída padrão.

Este projeto permite aprofundar conhecimentos sobre **funções variádicas**, especificadores de formato, recursividade e gestão de saída em baixo nível na linguagem C.

### Protótipo da Função

```c
int ft_printf(const char *format, ...);
```

A função devolve o número total de caracteres escritos, incluindo os caracteres normais da string e os produzidos pelas conversões.

## 🔤 Conversões Suportadas

A implementação suporta os seguintes especificadores de formato:

| Especificador | Descrição |
|:---:|---|
| `%c` | Escreve um único caractere. |
| `%s` | Escreve uma string. Para ponteiros nulos, apresenta `(null)`. |
| `%p` | Escreve um endereço de memória em hexadecimal, precedido de `0x`. Para ponteiros nulos, apresenta `(nil)`. |
| `%d` | Escreve um número inteiro decimal com sinal. |
| `%i` | Escreve um número inteiro decimal com sinal. |
| `%u` | Escreve um número inteiro decimal sem sinal. |
| `%x` | Escreve um número hexadecimal com letras minúsculas. |
| `%X` | Escreve um número hexadecimal com letras maiúsculas. |
| `%%` | Escreve o caractere `%`. |

## ⚙️ Instruções de Utilização

### Compilação

Depois de clonar o repositório e aceder à pasta do projeto, executa:

```bash
make
```

Este comando compila os ficheiros e gera a biblioteca estática `libftprintf.a`.

### Comandos do Makefile

| Comando | Descrição |
|---|---|
| `make` | Compila o projeto. |
| `make clean` | Remove os ficheiros objeto. |
| `make fclean` | Remove os ficheiros objeto e a biblioteca compilada. |
| `make re` | Limpa os ficheiros gerados e recompila o projeto. |

### Como Utilizar

Para utilizar a função noutro programa em C, inclui o cabeçalho do projeto:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Olá, %s! Tens %d mensagens.\n", "Sabrina", 42);
    return (0);
}
```

Compila o programa através da ligação à biblioteca gerada:

```bash
cc -Wall -Wextra -Werror -Ift_printf main.c \
    ft_printf/libftprintf.a -o exemplo
```

Executa o programa:

```bash
./exemplo
```

## 🧠 Algoritmo e Estruturas de Dados

### 1. Percurso e Interpretação da String de Formato

A função `ft_printf()` percorre a string de formato da esquerda para a direita, utilizando um índice (`i`).

- Quando o caractere atual não corresponde ao símbolo `%`, é escrito diretamente através de `write()`.
- Quando encontra `%`, o caractere seguinte é interpretado como um especificador de conversão e enviado para a função `print_conversion()`.

Esta abordagem permite processar a string numa única passagem, sem criar uma string formatada intermédia nem armazenar toda a saída em memória.

### 2. Gestão dos Argumentos Variádicos

A implementação utiliza a biblioteca `<stdarg.h>` para gerir um número variável de argumentos.

São utilizadas as seguintes macros:

- `va_list`: Armazena o estado da lista de argumentos variádicos.
- `va_start()`: Inicializa a lista de argumentos.
- `va_arg()`: Obtém o argumento seguinte, utilizando o tipo esperado.
- `va_end()`: Termina a utilização da lista de argumentos.

A função `print_conversion()` recebe um ponteiro para `va_list`, permitindo consumir os argumentos da mesma sequência inicializada por `ft_printf()`.

Cada especificador deve obter o argumento correspondente com o tipo correto, uma vez que os argumentos variádicos não disponibilizam informação de tipo durante a execução.

### 3. Conversões Numéricas e Recursividade

As conversões numéricas são realizadas através de funções recursivas, evitando a necessidade de criar strings temporárias ou buffers alocados dinamicamente.

**Inteiros decimais — `ft_putnbr_fd()`**

- Utiliza a divisão por 10 para separar os algarismos.
- A recursividade permite escrever primeiro os algarismos mais significativos.
- Os números negativos são tratados através da escrita do sinal `-` e da conversão do valor para `long`, permitindo também tratar corretamente o menor valor de `int`.

**Inteiros sem sinal — `ft_unsigned_fd()`**

- Aplica a mesma estratégia de divisão recursiva em base 10.
- Escreve números decimais sem sinal.

**Valores hexadecimais — `ft_unsignedhexa_fd()`**

- Converte os números utilizando a base 16.
- Utiliza o resto da divisão como índice numa tabela de caracteres hexadecimais.
- Seleciona letras minúsculas ou maiúsculas consoante o especificador (`%x` ou `%X`).

**Ponteiros — `ft_putptr_fd()`**

- Escreve o prefixo `0x`.
- Converte o endereço do ponteiro para `unsigned long`.
- Delega a escrita dos algarismos hexadecimais à função `ft_unsignedlonghexa_fd()`.
- Trata separadamente os ponteiros nulos, apresentando `(nil)`.

### 4. Estruturas de Dados e Decisões de Implementação

A principal estrutura utilizada é `va_list`, necessária para aceder sequencialmente aos argumentos variádicos.

São também utilizadas duas variáveis inteiras fundamentais:

- `i`: Controla a posição atual na string de formato.
- `count`: Contabiliza o número total de caracteres escritos.

A implementação não necessita de arrays, listas ligadas ou buffers para armazenar o resultado.

É utilizada uma abordagem de **processamento em fluxo**, na qual cada caractere é interpretado e escrito assim que é processado.

Esta decisão permite reduzir a utilização de memória, evitar alocações dinâmicas desnecessárias e manter a implementação simples e eficiente.

A recursividade nas conversões numéricas permite escrever os algarismos pela ordem correta, sem necessidade de inverter sequências ou utilizar buffers temporários.

## 📚 Recursos e Referências

Os seguintes recursos foram utilizados durante o desenvolvimento:

- Enunciado oficial do projeto **ft_printf** da 42 (`en.subject.pdf`).
- Documentação da linguagem C e da biblioteca padrão.
- Documentação de `<stdarg.h>` para gestão de argumentos variádicos.
- Manual da chamada de sistema `write()`.
- Comportamento da função `printf()` da biblioteca padrão, utilizado como referência para as conversões.
- **Inteligência Artificial (ChatGPT / Claude):** utilizada como ferramenta de apoio para esclarecer conceitos da linguagem C, compreender funções variádicas e discutir decisões de implementação.
- **Vibe Coding:** utilizado como apoio à organização e estruturação do projeto, nomeadamente no planeamento da distribuição dos ficheiros e da organização das funções.

## 📁 Estrutura do Projeto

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

## 👩‍💻 Autora

**sabsilva**

Estudante da 42 Common Core

---

<p align="center">
  Desenvolvido com ❤️ e C
</p>
