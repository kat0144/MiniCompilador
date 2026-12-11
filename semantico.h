/* semantico.h - tabela de simbolos e regras S1 e S2 (combinar com quem faz a semantica) */
#ifndef SEMANTICO_H
#define SEMANTICO_H

/* S1: insere a variavel com valor 0; se ja existir, imprime
   "Erro semantico (linha N): variavel 'x' ja declarada" e encerra com exit(1). */
void sem_declarar(const char *nome, int linha);

/* S2: se a variavel nao existir, imprime
   "Erro semantico (linha N): variavel 'y' nao declarada" e encerra com exit(1). */
void sem_verificar(const char *nome, int linha);

/* Leitura e escrita do valor (usadas so na execucao). */
int  sem_valor(const char *nome);
void sem_atribuir(const char *nome, int valor);

#endif
