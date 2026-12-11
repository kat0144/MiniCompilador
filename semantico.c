/* semantico.c - tabela de simbolos e regras semanticas S1 e S2
 *
 * A tabela de simbolos e um vetor de {nome, valor}. Ela da ao compilador
 * a "memoria" que a gramatica nao tem: quais variaveis ja foram declaradas.
 *
 *   S1 (declaracao duplicada): verificada em decl, antes de inserir o nome.
 *   S2 (variavel nao declarada): verificada em atrib e em fator.
 *
 * O parser so chama sem_declarar e sem_verificar na passagem 1.
 * sem_valor e sem_atribuir sao usadas na passagem 2 (execucao).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantico.h"
#include "lexer.h"      /* MAX_LEXEMA */

#define MAX_SIMBOLOS 100

typedef struct {
    char nome[MAX_LEXEMA];
    int valor;
} Simbolo;

static Simbolo tabela[MAX_SIMBOLOS];
static int qtd_simbolos = 0;

/* Procura o nome na tabela. Devolve o indice ou -1 se nao existir. */
static int buscar(const char *nome) {
    for (int i = 0; i < qtd_simbolos; i++)
        if (strcmp(tabela[i].nome, nome) == 0)
            return i;
    return -1;
}

/* Regra S1: um nome so pode ser declarado uma vez. */
void sem_declarar(const char *nome, int linha) {
    if (buscar(nome) != -1) {
        printf("Erro semantico (linha %d): variavel '%s' ja declarada\n", linha, nome);
        exit(1);
    }
    if (qtd_simbolos == MAX_SIMBOLOS) {
        printf("Erro semantico (linha %d): limite de %d variaveis atingido\n",
               linha, MAX_SIMBOLOS);
        exit(1);
    }
    strcpy(tabela[qtd_simbolos].nome, nome);
    tabela[qtd_simbolos].valor = 0;      /* toda variavel comeca com 0 */
    qtd_simbolos++;
}

/* Regra S2: todo identificador usado precisa estar na tabela. */
void sem_verificar(const char *nome, int linha) {
    if (buscar(nome) == -1) {
        printf("Erro semantico (linha %d): variavel '%s' nao declarada\n", linha, nome);
        exit(1);
    }
}

/* Usadas na execucao. A passagem 1 ja garantiu que o nome existe. */
int sem_valor(const char *nome) {
    return tabela[buscar(nome)].valor;
}

void sem_atribuir(const char *nome, int valor) {
    tabela[buscar(nome)].valor = valor;
}
