#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "preproc.h"
#include "lexer.h"
#include "parser.h"

/* Mostra o texto limpo com o numero de cada linha. */
static void imprimir_texto(const char *texto) {
    int linha = 1;
    printf("%3d | ", linha);
    for (int i = 0; texto[i] != '\0'; i++) {
        putchar(texto[i]);
        if (texto[i] == '\n' && texto[i + 1] != '\0')
            printf("%3d | ", ++linha);
    }
    size_t n = strlen(texto);
    if (n == 0 || texto[n - 1] != '\n')
        putchar('\n');
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Uso: ./minipt arquivo.mpt\n");
        return 1;
    }

    char *texto = preprocessar(argv[1]);
    printf("=== PRE-PROCESSAMENTO ===\n");
    imprimir_texto(texto);

    printf("\n=== TOKENS ===\n");
    int quantidade;
    Token *tokens = analisar_lexico(texto, &quantidade);
    imprimir_tokens(tokens, quantidade);

    printf("\n=== ANALISE SINTATICA E SEMANTICA ===\n");
    analisar_programa(tokens, 1);
    printf("OK\n");

    printf("\n=== EXECUCAO ===\n");
    analisar_programa(tokens, 2);

    free(tokens);
    free(texto);
    return 0;
}
