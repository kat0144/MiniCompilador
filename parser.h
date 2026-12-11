/* parser.h - analisador sintatico por descida recursiva + execucao */
#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

/* passagem 1: confere a gramatica e as regras S1/S2, sem executar.
   passagem 2: executa o programa. */
void analisar_programa(Token *lista, int num_passagem);

#endif
