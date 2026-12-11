#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

#define MAIOR_NUMERO 2147483647LL

static Token *lista;
static int qtd, capacidade;

static void adicionar(TipoToken tipo, const char *inicio, int tamanho, int linha) {
    if (qtd == capacidade) {
        capacidade = (capacidade == 0) ? 64 : capacidade * 2;
        lista = realloc(lista, capacidade * sizeof(Token));
    }
    lista[qtd].tipo = tipo;
    memcpy(lista[qtd].lexema, inicio, tamanho);
    lista[qtd].lexema[tamanho] = '\0';
    lista[qtd].linha = linha;
    qtd++;
}

static TipoToken classificar_palavra(const char *lexema) {
    if (strcmp(lexema, "inteiro") == 0)  return T_INTEIRO;
    if (strcmp(lexema, "escreva") == 0)  return T_ESCREVA;
    if (strcmp(lexema, "se") == 0)       return T_SE;
    if (strcmp(lexema, "enquanto") == 0) return T_ENQUANTO;
    return T_ID;
}

/* unsigned char: char negativo (letra acentuada) em ctype.h e comportamento indefinido */
static int eh_letra(unsigned char c)  { return isalpha(c) || c == '_'; }
static int eh_digito(unsigned char c) { return isdigit(c); }

Token *analisar_lexico(const char *texto, int *quantidade) {
    lista = NULL;
    qtd = capacidade = 0;
    int linha = 1, i = 0;

    while (texto[i] != '\0') {
        unsigned char c = (unsigned char)texto[i];

        if (c == ' ')  { i++; continue; }
        if (c == '\n') { linha++; i++; continue; }

        /* identificador ou palavra reservada */
        if (eh_letra(c)) {
            int inicio = i;
            while (eh_letra(texto[i]) || eh_digito(texto[i]))
                i++;
            if (i - inicio > MAX_LEXEMA - 1) {
                printf("Erro lexico (linha %d): identificador com mais de 31 caracteres\n", linha);
                exit(1);
            }
            adicionar(T_ID, &texto[inicio], i - inicio, linha);
            lista[qtd - 1].tipo = classificar_palavra(lista[qtd - 1].lexema);
            continue;
        }

        /* numero, conferindo o limite do int */
        if (eh_digito(c)) {
            int inicio = i;
            long long valor = 0;
            int estourou = 0;
            while (eh_digito(texto[i])) {
                valor = valor * 10 + (texto[i] - '0');
                if (valor > MAIOR_NUMERO) {
                    estourou = 1;
                    valor = MAIOR_NUMERO;
                }
                i++;
            }
            if (estourou) {
                printf("Erro lexico (linha %d): numero '%.*s' excede o limite de 2147483647\n",
                       linha, i - inicio, &texto[inicio]);
                exit(1);
            }
            adicionar(T_NUM, &texto[inicio], i - inicio, linha);
            continue;
        }

        /* '=' ou '==' */
        if (c == '=') {
            if (texto[i + 1] == '=') {
                adicionar(T_IGUAL, &texto[i], 2, linha);
                i += 2;
            } else {
                adicionar(T_ATRIB, &texto[i], 1, linha);
                i++;
            }
            continue;
        }

        TipoToken tipo;
        switch (c) {
            case '+': tipo = T_MAIS;   break;
            case '-': tipo = T_MENOS;  break;
            case '*': tipo = T_MULT;   break;
            case '/': tipo = T_DIV;    break;
            case '>': tipo = T_MAIOR;  break;
            case '<': tipo = T_MENOR;  break;
            case ';': tipo = T_PVIRG;  break;
            case '(': tipo = T_APAR;   break;
            case ')': tipo = T_FPAR;   break;
            case '{': tipo = T_ACHAVE; break;
            case '}': tipo = T_FCHAVE; break;
            default:
                if (c >= 32 && c < 127)
                    printf("Erro lexico (linha %d): caractere '%c' invalido\n", linha, c);
                else
                    printf("Erro lexico (linha %d): caractere de codigo %d invalido\n", linha, c);
                exit(1);
        }
        adicionar(tipo, &texto[i], 1, linha);
        i++;
    }

    adicionar(T_EOF, "", 0, linha);
    *quantidade = qtd;
    return lista;
}

const char *nome_token(TipoToken tipo) {
    static const char *nomes[] = {
        "T_INTEIRO", "T_ESCREVA", "T_SE", "T_ENQUANTO", "T_ID", "T_NUM",
        "T_MAIS", "T_MENOS", "T_MULT", "T_DIV", "T_ATRIB",
        "T_MAIOR", "T_MENOR", "T_IGUAL",
        "T_PVIRG", "T_APAR", "T_FPAR", "T_ACHAVE", "T_FCHAVE", "T_EOF"
    };
    return nomes[tipo];
}

void imprimir_tokens(const Token *lista_tokens, int quantidade) {
    printf("%-6s| %-14s| %s\n", "Linha", "Lexema", "Token");
    printf("------+---------------+-----------\n");
    for (int k = 0; k < quantidade; k++)
        printf("%-6d| %-14s| %s\n", lista_tokens[k].linha,
               lista_tokens[k].tipo == T_EOF ? "(fim)" : lista_tokens[k].lexema,
               nome_token(lista_tokens[k].tipo));
}
