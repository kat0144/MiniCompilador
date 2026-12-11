/* teste_parser.c - testa o parser SEM o lexico, com tokens montados a mao.
 *
 * Compilar: gcc -std=c99 -Wall -o teste_parser teste_parser.c parser.c semantico.c
 * Rodar:    ./teste_parser 1   (casos de 1 a 12)
 *
 * Quando o lexico estiver pronto, este arquivo pode ser apagado.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"
#include "semantico.h"

/* ---------- montagem de tokens ---------- */
static Token lista[200];
static int n;

static void tk(TipoToken tipo, const char *lexema, int linha) {
    lista[n].tipo = tipo;
    strcpy(lista[n].lexema, lexema);
    lista[n].linha = linha;
    n++;
}

int main(int argc, char **argv) {
    int caso = argc > 1 ? atoi(argv[1]) : 1;
    n = 0;

    switch (caso) {
    case 1:
        /* escreva(2 + 3 * 4);     -> 14 (precedencia)
           escreva(10 - 3 - 2);    -> 5  (associatividade a esquerda)
           escreva((1 + 2) * 3);   -> 9  (parenteses) */
        tk(T_ESCREVA,"escreva",1); tk(T_APAR,"(",1);
        tk(T_NUM,"2",1); tk(T_MAIS,"+",1); tk(T_NUM,"3",1); tk(T_MULT,"*",1); tk(T_NUM,"4",1);
        tk(T_FPAR,")",1); tk(T_PVIRG,";",1);

        tk(T_ESCREVA,"escreva",2); tk(T_APAR,"(",2);
        tk(T_NUM,"10",2); tk(T_MENOS,"-",2); tk(T_NUM,"3",2); tk(T_MENOS,"-",2); tk(T_NUM,"2",2);
        tk(T_FPAR,")",2); tk(T_PVIRG,";",2);

        tk(T_ESCREVA,"escreva",3); tk(T_APAR,"(",3);
        tk(T_APAR,"(",3); tk(T_NUM,"1",3); tk(T_MAIS,"+",3); tk(T_NUM,"2",3); tk(T_FPAR,")",3);
        tk(T_MULT,"*",3); tk(T_NUM,"3",3);
        tk(T_FPAR,")",3); tk(T_PVIRG,";",3);
        tk(T_EOF,"",3);
        break;
    case 2:
        /* escreva(5 + );  -> Erro sintatico (linha 1): esperado expressao, encontrado ')' */
        tk(T_ESCREVA,"escreva",1); tk(T_APAR,"(",1);
        tk(T_NUM,"5",1); tk(T_MAIS,"+",1);
        tk(T_FPAR,")",1); tk(T_PVIRG,";",1);
        tk(T_EOF,"",1);
        break;
    case 3:
        /* escreva(7)      (sem ';')
           escreva(8);     -> Erro sintatico (linha 2): esperado ';', encontrado 'escreva' */
        tk(T_ESCREVA,"escreva",1); tk(T_APAR,"(",1); tk(T_NUM,"7",1); tk(T_FPAR,")",1);
        tk(T_ESCREVA,"escreva",2); tk(T_APAR,"(",2); tk(T_NUM,"8",2); tk(T_FPAR,")",2); tk(T_PVIRG,";",2);
        tk(T_EOF,"",2);
        break;
    case 4:
        /* escreva(10 / 0);  -> passagem 1 OK; passagem 2: Erro de execucao (linha 1): divisao por zero */
        tk(T_ESCREVA,"escreva",1); tk(T_APAR,"(",1);
        tk(T_NUM,"10",1); tk(T_DIV,"/",1); tk(T_NUM,"0",1);
        tk(T_FPAR,")",1); tk(T_PVIRG,";",1);
        tk(T_EOF,"",1);
        break;
    case 5:
        /* inteiro x; inteiro y; x = 10; y = x * 2 + 5; escreva(y);  -> 25 */
        tk(T_INTEIRO,"inteiro",1); tk(T_ID,"x",1); tk(T_PVIRG,";",1);
        tk(T_INTEIRO,"inteiro",2); tk(T_ID,"y",2); tk(T_PVIRG,";",2);
        tk(T_ID,"x",3); tk(T_ATRIB,"=",3); tk(T_NUM,"10",3); tk(T_PVIRG,";",3);
        tk(T_ID,"y",4); tk(T_ATRIB,"=",4); tk(T_ID,"x",4); tk(T_MULT,"*",4); tk(T_NUM,"2",4);
        tk(T_MAIS,"+",4); tk(T_NUM,"5",4); tk(T_PVIRG,";",4);
        tk(T_ESCREVA,"escreva",5); tk(T_APAR,"(",5); tk(T_ID,"y",5); tk(T_FPAR,")",5); tk(T_PVIRG,";",5);
        tk(T_EOF,"",5);
        break;
    case 6:
        /* erro_semantico1.mpt (S2, lado esquerdo):
           inteiro x; x = 1; y = x + 2; escreva(y);
           -> Erro semantico (linha 3): variavel 'y' nao declarada */
        tk(T_INTEIRO,"inteiro",1); tk(T_ID,"x",1); tk(T_PVIRG,";",1);
        tk(T_ID,"x",2); tk(T_ATRIB,"=",2); tk(T_NUM,"1",2); tk(T_PVIRG,";",2);
        tk(T_ID,"y",3); tk(T_ATRIB,"=",3); tk(T_ID,"x",3); tk(T_MAIS,"+",3); tk(T_NUM,"2",3); tk(T_PVIRG,";",3);
        tk(T_ESCREVA,"escreva",4); tk(T_APAR,"(",4); tk(T_ID,"y",4); tk(T_FPAR,")",4); tk(T_PVIRG,";",4);
        tk(T_EOF,"",4);
        break;
    case 7:
        /* erro_semantico2.mpt (S1): inteiro x; inteiro x;
           -> Erro semantico (linha 2): variavel 'x' ja declarada */
        tk(T_INTEIRO,"inteiro",1); tk(T_ID,"x",1); tk(T_PVIRG,";",1);
        tk(T_INTEIRO,"inteiro",2); tk(T_ID,"x",2); tk(T_PVIRG,";",2);
        tk(T_EOF,"",2);
        break;
    case 8:
        /* S2 no lado direito: inteiro x; x = z + 1;
           -> Erro semantico (linha 2): variavel 'z' nao declarada */
        tk(T_INTEIRO,"inteiro",1); tk(T_ID,"x",1); tk(T_PVIRG,";",1);
        tk(T_ID,"x",2); tk(T_ATRIB,"=",2); tk(T_ID,"z",2); tk(T_MAIS,"+",2); tk(T_NUM,"1",2); tk(T_PVIRG,";",2);
        tk(T_EOF,"",2);
        break;
    case 9:
        /* valido2.mpt (fatorial):
           inteiro n; inteiro fat; n = 5; fat = 1;
           enquanto (n > 0) { fat = fat * n; n = n - 1; }
           escreva(fat);   -> 120 */
        tk(T_INTEIRO,"inteiro",2); tk(T_ID,"n",2); tk(T_PVIRG,";",2);
        tk(T_INTEIRO,"inteiro",3); tk(T_ID,"fat",3); tk(T_PVIRG,";",3);
        tk(T_ID,"n",4); tk(T_ATRIB,"=",4); tk(T_NUM,"5",4); tk(T_PVIRG,";",4);
        tk(T_ID,"fat",5); tk(T_ATRIB,"=",5); tk(T_NUM,"1",5); tk(T_PVIRG,";",5);
        tk(T_ENQUANTO,"enquanto",6); tk(T_APAR,"(",6); tk(T_ID,"n",6); tk(T_MAIOR,">",6); tk(T_NUM,"0",6);
        tk(T_FPAR,")",6); tk(T_ACHAVE,"{",6);
        tk(T_ID,"fat",7); tk(T_ATRIB,"=",7); tk(T_ID,"fat",7); tk(T_MULT,"*",7); tk(T_ID,"n",7); tk(T_PVIRG,";",7);
        tk(T_ID,"n",8); tk(T_ATRIB,"=",8); tk(T_ID,"n",8); tk(T_MENOS,"-",8); tk(T_NUM,"1",8); tk(T_PVIRG,";",8);
        tk(T_FCHAVE,"}",9);
        tk(T_ESCREVA,"escreva",10); tk(T_APAR,"(",10); tk(T_ID,"fat",10); tk(T_FPAR,")",10); tk(T_PVIRG,";",10);
        tk(T_EOF,"",10);
        break;
    case 10:
        /* valido3.mpt (soma dos pares de 1 a 10, se dentro de enquanto):
           inteiro i; inteiro soma; i = 1; soma = 0;
           enquanto (i < 11) { se (i / 2 * 2 == i) { soma = soma + i; } i = i + 1; }
           escreva(soma);   -> 30 */
        tk(T_INTEIRO,"inteiro",2); tk(T_ID,"i",2); tk(T_PVIRG,";",2);
        tk(T_INTEIRO,"inteiro",3); tk(T_ID,"soma",3); tk(T_PVIRG,";",3);
        tk(T_ID,"i",4); tk(T_ATRIB,"=",4); tk(T_NUM,"1",4); tk(T_PVIRG,";",4);
        tk(T_ID,"soma",5); tk(T_ATRIB,"=",5); tk(T_NUM,"0",5); tk(T_PVIRG,";",5);
        tk(T_ENQUANTO,"enquanto",6); tk(T_APAR,"(",6); tk(T_ID,"i",6); tk(T_MENOR,"<",6); tk(T_NUM,"11",6);
        tk(T_FPAR,")",6); tk(T_ACHAVE,"{",6);
        tk(T_SE,"se",7); tk(T_APAR,"(",7); tk(T_ID,"i",7); tk(T_DIV,"/",7); tk(T_NUM,"2",7); tk(T_MULT,"*",7);
        tk(T_NUM,"2",7); tk(T_IGUAL,"==",7); tk(T_ID,"i",7); tk(T_FPAR,")",7); tk(T_ACHAVE,"{",7);
        tk(T_ID,"soma",8); tk(T_ATRIB,"=",8); tk(T_ID,"soma",8); tk(T_MAIS,"+",8); tk(T_ID,"i",8); tk(T_PVIRG,";",8);
        tk(T_FCHAVE,"}",9);
        tk(T_ID,"i",10); tk(T_ATRIB,"=",10); tk(T_ID,"i",10); tk(T_MAIS,"+",10); tk(T_NUM,"1",10); tk(T_PVIRG,";",10);
        tk(T_FCHAVE,"}",11);
        tk(T_ESCREVA,"escreva",12); tk(T_APAR,"(",12); tk(T_ID,"soma",12); tk(T_FPAR,")",12); tk(T_PVIRG,";",12);
        tk(T_EOF,"",12);
        break;
    case 11:
        /* erro_sintatico3.mpt: inteiro x; se (x > 1 { escreva(x); }
           -> Erro sintatico (linha 2): esperado ')', encontrado '{' */
        tk(T_INTEIRO,"inteiro",1); tk(T_ID,"x",1); tk(T_PVIRG,";",1);
        tk(T_SE,"se",2); tk(T_APAR,"(",2); tk(T_ID,"x",2); tk(T_MAIOR,">",2); tk(T_NUM,"1",2);
        tk(T_ACHAVE,"{",2); tk(T_ESCREVA,"escreva",2); tk(T_APAR,"(",2); tk(T_ID,"x",2); tk(T_FPAR,")",2);
        tk(T_PVIRG,";",2); tk(T_FCHAVE,"}",2);
        tk(T_EOF,"",2);
        break;
    case 12:
        /* declaracao dentro de laco nao zera nem acusa "ja declarada":
           inteiro i; i = 0;
           enquanto (i < 3) { inteiro t; t = t + 1; escreva(t); i = i + 1; }
           -> 1, 2, 3 */
        tk(T_INTEIRO,"inteiro",1); tk(T_ID,"i",1); tk(T_PVIRG,";",1);
        tk(T_ID,"i",2); tk(T_ATRIB,"=",2); tk(T_NUM,"0",2); tk(T_PVIRG,";",2);
        tk(T_ENQUANTO,"enquanto",3); tk(T_APAR,"(",3); tk(T_ID,"i",3); tk(T_MENOR,"<",3); tk(T_NUM,"3",3);
        tk(T_FPAR,")",3); tk(T_ACHAVE,"{",3);
        tk(T_INTEIRO,"inteiro",4); tk(T_ID,"t",4); tk(T_PVIRG,";",4);
        tk(T_ID,"t",5); tk(T_ATRIB,"=",5); tk(T_ID,"t",5); tk(T_MAIS,"+",5); tk(T_NUM,"1",5); tk(T_PVIRG,";",5);
        tk(T_ESCREVA,"escreva",6); tk(T_APAR,"(",6); tk(T_ID,"t",6); tk(T_FPAR,")",6); tk(T_PVIRG,";",6);
        tk(T_ID,"i",7); tk(T_ATRIB,"=",7); tk(T_ID,"i",7); tk(T_MAIS,"+",7); tk(T_NUM,"1",7); tk(T_PVIRG,";",7);
        tk(T_FCHAVE,"}",8);
        tk(T_EOF,"",8);
        break;
    default:
        printf("caso desconhecido\n");
        return 1;
    }

    printf("=== ANALISE SINTATICA E SEMANTICA ===\n");
    analisar_programa(lista, 1);
    printf("OK\n");

    printf("=== EXECUCAO ===\n");
    analisar_programa(lista, 2);
    return 0;
}
