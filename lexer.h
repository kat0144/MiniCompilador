#ifndef LEXER_H
#define LEXER_H

typedef enum {
    T_INTEIRO, T_ESCREVA, T_SE, T_ENQUANTO,      /* palavras reservadas */
    T_ID, T_NUM,                                 /* identificador e numero */
    T_MAIS, T_MENOS, T_MULT, T_DIV,              /* operadores aritmeticos */
    T_ATRIB,                                     /* = */
    T_MAIOR, T_MENOR, T_IGUAL,                   /* operadores relacionais */
    T_PVIRG, T_APAR, T_FPAR, T_ACHAVE, T_FCHAVE, /* delimitadores */
    T_EOF                                        /* fim do arquivo */
} TipoToken;

#define MAX_LEXEMA 32   /* identificador: no maximo 31 caracteres + '\0' */

typedef struct {
    TipoToken tipo;
    char lexema[MAX_LEXEMA];
    int linha;
} Token;

/* Devolve um vetor de tokens terminado por T_EOF. Em erro lexico, imprime e encerra. */
Token *analisar_lexico(const char *texto, int *quantidade);

const char *nome_token(TipoToken tipo);

void imprimir_tokens(const Token *lista, int quantidade);

#endif
