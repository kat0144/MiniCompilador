#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "preproc.h"

static char *ler_arquivo(const char *caminho) {
    FILE *f = fopen(caminho, "rb");
    if (f == NULL) {
        printf("Erro: nao foi possivel abrir o arquivo '%s'\n", caminho);
        exit(1);
    }
    fseek(f, 0, SEEK_END);
    long tamanho = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *conteudo = malloc(tamanho + 1);
    size_t lidos = fread(conteudo, 1, tamanho, f);
    conteudo[lidos] = '\0';
    fclose(f);
    return conteudo;
}

char *preprocessar(const char *caminho) {
    char *fonte = ler_arquivo(caminho);
    char *saida = malloc(strlen(fonte) + 1);
    size_t j = 0;
    int em_comentario = 0;

    for (size_t i = 0; fonte[i] != '\0'; i++) {
        char c = fonte[i];

        if (c == '\n') {
            if (j > 0 && saida[j - 1] == ' ')   /* tira espaco do fim da linha */
                j--;
            saida[j++] = '\n';                  /* a quebra de linha sempre fica */
            em_comentario = 0;
            continue;
        }
        if (em_comentario)
            continue;
        if (c == '#') {                         /* comentario ate o fim da linha */
            em_comentario = 1;
            continue;
        }
        if (c == '\t' || c == '\r')
            c = ' ';
        if (c == ' ' && (j == 0 || saida[j - 1] == '\n' || saida[j - 1] == ' '))
            continue;                           /* sem espaco no inicio nem repetido */

        saida[j++] = c;
    }

    if (j > 0 && saida[j - 1] == ' ')
        j--;
    saida[j] = '\0';
    free(fonte);
    return saida;
}
