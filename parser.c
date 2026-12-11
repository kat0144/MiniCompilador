/* parser.c - analisador sintatico (descida recursiva) e execucao em duas passagens
 *
 * Cada nao terminal da GLC (secao 5 da especificacao) vira uma funcao.
 * As mesmas funcoes rodam duas vezes sobre a lista de tokens:
 *   passagem 1 (executando = 0): confere a gramatica e as regras S1/S2;
 *   passagem 2 (executando = 1): calcula as expressoes e executa os comandos.
 *
 * Todas as producoes da GLC estao implementadas.
 */
#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "semantico.h"

/* ---------- estado do parser ---------- */
static Token *tokens;     /* lista vinda do lexico, termina em T_EOF */
static int pos;           /* indice do token atual */
static int passagem;      /* 1 ou 2 */
static int executando;    /* 1 = calcula e executa; 0 = so percorre */

/* prototipos: as funcoes se chamam umas as outras (recursao) */
static void programa(void);
static void lista_cmd(void);
static void cmd(void);
static void decl(void);
static void atrib(void);
static void escrita(void);
static void se(void);
static void enquanto(void);
static void bloco(void);
static int  cond(void);
static int  expr(void);
static int  termo(void);
static int  fator(void);

/* ---------- funcoes auxiliares ---------- */

static Token *atual(void) {
    return &tokens[pos];
}

static void avanca(void) {
    if (tokens[pos].tipo != T_EOF)   /* nunca passa do fim */
        pos++;
}

/* Como o token aparece na mensagem "esperado ..." */
static const char *descricao(TipoToken t) {
    switch (t) {
        case T_INTEIRO:  return "'inteiro'";
        case T_ESCREVA:  return "'escreva'";
        case T_SE:       return "'se'";
        case T_ENQUANTO: return "'enquanto'";
        case T_ID:       return "identificador";
        case T_NUM:      return "numero";
        case T_MAIS:     return "'+'";
        case T_MENOS:    return "'-'";
        case T_MULT:     return "'*'";
        case T_DIV:      return "'/'";
        case T_ATRIB:    return "'='";
        case T_MAIOR:    return "'>'";
        case T_MENOR:    return "'<'";
        case T_IGUAL:    return "'=='";
        case T_PVIRG:    return "';'";
        case T_APAR:     return "'('";
        case T_FPAR:     return "')'";
        case T_ACHAVE:   return "'{'";
        case T_FCHAVE:   return "'}'";
        case T_EOF:      return "fim do arquivo";
    }
    return "?";
}

/* Erro sintatico: informa o que era esperado e o que foi encontrado. */
static void erro_sintatico(const char *esperado) {
    Token *t = atual();
    if (t->tipo == T_EOF)
        printf("Erro sintatico (linha %d): esperado %s, encontrado fim do arquivo\n",
               t->linha, esperado);
    else
        printf("Erro sintatico (linha %d): esperado %s, encontrado '%s'\n",
               t->linha, esperado, t->lexema);
    exit(1);
}

/* Confere um terminal da gramatica: se o token atual for o esperado,
   avanca; senao, erro sintatico. */
static void consome(TipoToken esperado) {
    if (atual()->tipo == esperado)
        avanca();
    else
        erro_sintatico(descricao(esperado));
}

/* ---------- ponto de entrada ---------- */

void analisar_programa(Token *lista, int num_passagem) {
    tokens = lista;
    pos = 0;
    passagem = num_passagem;
    executando = (num_passagem == 2);
    programa();
}

/* ---------- uma funcao por nao terminal ---------- */

/* programa -> lista_cmd EOF */
static void programa(void) {
    lista_cmd();
    consome(T_EOF);   /* sobrou algo, como um '}' a mais */
}

/* lista_cmd -> cmd lista_cmd | e
   A recursao a direita vira um laco: para em '}' (fim de bloco) ou EOF. */
static void lista_cmd(void) {
    while (atual()->tipo != T_FCHAVE && atual()->tipo != T_EOF)
        cmd();
}

/* cmd -> decl | atrib | escrita | se | enquanto
   A producao e escolhida pelo token atual (conjuntos FIRST). */
static void cmd(void) {
    switch (atual()->tipo) {
        case T_INTEIRO: decl();    break;
        case T_ID:      atrib();   break;
        case T_ESCREVA:  escrita();  break;
        case T_SE:       se();       break;
        case T_ENQUANTO: enquanto(); break;
        default: erro_sintatico("comando");
    }
}

/* decl -> 'inteiro' ID ';'
   Cria a variavel so na passagem 1. Na execucao nao faz nada; por isso um
   'inteiro x;' dentro de um enquanto nao zera x a cada volta. */
static void decl(void) {
    consome(T_INTEIRO);
    Token *id = atual();
    consome(T_ID);
    consome(T_PVIRG);
    if (passagem == 1)
        sem_declarar(id->lexema, id->linha);            /* regra S1 */
}

/* atrib -> ID '=' expr ';' */
static void atrib(void) {
    Token *id = atual();
    consome(T_ID);
    if (passagem == 1)
        sem_verificar(id->lexema, id->linha);           /* regra S2 (lado esquerdo) */
    consome(T_ATRIB);
    int v = expr();
    consome(T_PVIRG);
    if (executando)
        sem_atribuir(id->lexema, v);
}

/* escrita -> 'escreva' '(' expr ')' ';' */
static void escrita(void) {
    consome(T_ESCREVA);
    consome(T_APAR);
    int v = expr();
    consome(T_FPAR);
    consome(T_PVIRG);
    if (executando)
        printf("%d\n", v);
}

/* se -> 'se' '(' cond ')' bloco
   Executa o bloco com executando ligado so se a condicao for verdadeira;
   senao, percorre o bloco com ele desligado, so para pular os tokens. */
static void se(void) {
    consome(T_SE);
    consome(T_APAR);
    int v = cond();
    consome(T_FPAR);
    int salvo = executando;
    executando = executando && v;
    bloco();
    executando = salvo;
}

/* enquanto -> 'enquanto' '(' cond ')' bloco
   Guarda a posicao do primeiro token da condicao. Enquanto ela for
   verdadeira, executa o bloco e volta para essa posicao. Quando fica falsa
   (ou quando nada esta sendo executado, como na passagem 1), percorre o
   bloco uma vez com executando desligado e segue. */
static void enquanto(void) {
    consome(T_ENQUANTO);
    consome(T_APAR);
    int inicio = pos;               /* primeiro token da condicao */
    for (;;) {
        int v = cond();
        consome(T_FPAR);
        if (executando && v) {
            bloco();
            pos = inicio;           /* volta para avaliar a condicao de novo */
        } else {
            int salvo = executando;
            executando = 0;
            bloco();                /* so percorre, para pular os tokens */
            executando = salvo;
            break;
        }
    }
}

/* bloco -> '{' lista_cmd '}' */
static void bloco(void) {
    consome(T_ACHAVE);
    lista_cmd();
    consome(T_FCHAVE);
}

/* cond   -> expr op_rel expr
   op_rel -> '>' | '<' | '=='
   Devolve 1 (verdadeiro) ou 0 (falso). */
static int cond(void) {
    int a = expr();
    TipoToken op = atual()->tipo;
    if (op != T_MAIOR && op != T_MENOR && op != T_IGUAL)
        erro_sintatico("operador relacional ('>', '<' ou '==')");
    avanca();
    int b = expr();
    if (!executando)
        return 0;
    if (op == T_MAIOR) return a > b;
    if (op == T_MENOR) return a < b;
    return a == b;
}

/* expr  -> termo expr'
   expr' -> '+' termo expr' | '-' termo expr' | e
   expr' vira o laco while; isso mantem a associatividade a esquerda. */
static int expr(void) {
    int v = termo();
    while (atual()->tipo == T_MAIS || atual()->tipo == T_MENOS) {
        TipoToken op = atual()->tipo;
        avanca();
        int d = termo();
        if (executando)
            v = (op == T_MAIS) ? v + d : v - d;
    }
    return v;
}

/* termo  -> fator termo'
   termo' -> '*' fator termo' | '/' fator termo' | e */
static int termo(void) {
    int v = fator();
    while (atual()->tipo == T_MULT || atual()->tipo == T_DIV) {
        TipoToken op = atual()->tipo;
        int linha = atual()->linha;
        avanca();
        int d = fator();
        if (executando) {
            if (op == T_MULT) {
                v = v * d;
            } else {
                if (d == 0) {   /* regra verificada so na execucao */
                    printf("Erro de execucao (linha %d): divisao por zero\n", linha);
                    exit(1);
                }
                v = v / d;
            }
        }
    }
    return v;
}

/* fator -> NUM | ID | '(' expr ')' */
static int fator(void) {
    Token *t = atual();

    if (t->tipo == T_NUM) {
        int v = atoi(t->lexema);
        avanca();
        return v;
    }
    if (t->tipo == T_ID) {
        if (passagem == 1)
            sem_verificar(t->lexema, t->linha);         /* regra S2 */
        int v = executando ? sem_valor(t->lexema) : 0;
        avanca();
        return v;
    }
    if (t->tipo == T_APAR) {
        avanca();
        int v = expr();
        consome(T_FPAR);
        return v;
    }
    erro_sintatico("expressao");
    return 0;   /* nunca chega aqui: erro_sintatico encerra o programa */
}
