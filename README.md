# MiniPT

Interpretador da linguagem MiniPT, escrito em C, feito como trabalho final da disciplina de Compiladores (PUC Goiás).

Integrantes: Isadora Rocha Costa e Khatlleen.

## Finalidade da linguagem

MiniPT é uma linguagem imperativa pequena, com palavras-chave em português, para escrever programas simples de cálculo com variáveis inteiras. O interpretador lê um arquivo `.mpt`, passa pelo pré-processamento, pela análise léxica, sintática e semântica, e executa o programa mostrando o resultado na tela.

A linguagem tem um único tipo (inteiro) e cinco comandos:

| Comando | Sintaxe | Exemplo |
| --- | --- | --- |
| Declaração | `inteiro <id>;` | `inteiro x;` |
| Atribuição | `<id> = <expressão>;` | `x = x * 2 + 1;` |
| Escrita | `escreva(<expressão>);` | `escreva(x);` |
| Condicional | `se (<condição>) { <comandos> }` | `se (x > 10) { escreva(x); }` |
| Repetição | `enquanto (<condição>) { <comandos> }` | `enquanto (x > 0) { x = x - 1; }` |

As expressões usam `+ - * /` com a precedência usual e parênteses; a divisão é inteira. As condições comparam duas expressões com `>`, `<` ou `==`. Comentários começam com `#` e vão até o fim da linha. Toda variável precisa ser declarada antes do uso, e o escopo é global.

A especificação completa está em `docs/Especificacao_da_linguagem_MiniPT.pdf`.

## Como compilar e rodar

É preciso ter o `gcc` instalado (no Windows, MinGW).

```
gcc -std=c99 -Wall -o minipt main.c preproc.c lexer.c parser.c semantico.c
```

Linux:

```
./minipt testes/valido1.mpt
```

Windows (PowerShell):

```
.\minipt.exe testes\valido1.mpt
```

O programa imprime um bloco por fase:

1. `=== PRE-PROCESSAMENTO ===`: o texto limpo, com o número de cada linha;
2. `=== TOKENS ===`: a tabela linha | lexema | token;
3. `=== ANALISE SINTATICA E SEMANTICA ===`: `OK` ou a mensagem de erro;
4. `=== EXECUCAO ===`: a saída dos comandos `escreva`.

No primeiro erro, o programa mostra o tipo do erro, a linha e o motivo, e termina com código de saída 1. Chamado sem argumento, mostra `Uso: ./minipt arquivo.mpt`.

## Estrutura do projeto

| Arquivo | Responsabilidade |
| --- | --- |
| `main.c` | Lê o nome do arquivo, chama as fases em ordem e imprime os blocos |
| `preproc.c` / `preproc.h` | Lê o arquivo e gera o texto limpo |
| `lexer.c` / `lexer.h` | Reconhece os lexemas e gera a lista de tokens |
| `parser.c` / `parser.h` | Analisador sintático por descida recursiva e execução em duas passagens |
| `semantico.c` / `semantico.h` | Tabela de símbolos e regras semânticas S1 e S2 |
| `testes/` | Programas de teste, válidos e com erro |
| `saidas/` | Saída real do interpretador para cada teste |

## Pré-processamento

O pré-processador lê o arquivo inteiro e aplica, caractere por caractere:

1. `#` inicia um comentário, descartado até o fim da linha;
2. tabulação e `\r` viram espaço;
3. espaços repetidos viram um só;
4. espaços no início e no fim da linha são removidos;
5. linhas vazias são mantidas, para que os erros informem a linha correta.

Ele não reconhece tokens: um caractere inválido passa por ele e é rejeitado pelo léxico.

## Lista de tokens

| Categoria | Lexema | Token |
| --- | --- | --- |
| Palavra reservada | `inteiro` | `T_INTEIRO` |
| Palavra reservada | `escreva` | `T_ESCREVA` |
| Palavra reservada | `se` | `T_SE` |
| Palavra reservada | `enquanto` | `T_ENQUANTO` |
| Identificador | letra ou `_`, seguida de letras, dígitos ou `_` (até 31 caracteres) | `T_ID` |
| Número | um ou mais dígitos (até 2147483647) | `T_NUM` |
| Operador aritmético | `+` `-` `*` `/` | `T_MAIS` `T_MENOS` `T_MULT` `T_DIV` |
| Atribuição | `=` | `T_ATRIB` |
| Operador relacional | `>` `<` `==` | `T_MAIOR` `T_MENOR` `T_IGUAL` |
| Delimitador | `;` `(` `)` `{` `}` | `T_PVIRG` `T_APAR` `T_FPAR` `T_ACHAVE` `T_FCHAVE` |
| Fim de arquivo | (fim do texto) | `T_EOF` |

A linguagem diferencia maiúsculas de minúsculas: `Inteiro` é um identificador. Qualquer caractere fora desse alfabeto é erro léxico.

## Gramática

A gramática é LL(1), sem recursão à esquerda, e é analisada por descida recursiva: cada não terminal é uma função em C.

```
programa   → lista_cmd EOF
lista_cmd  → cmd lista_cmd | ε
cmd        → decl | atrib | escrita | se | enquanto
decl       → 'inteiro' ID ';'
atrib      → ID '=' expr ';'
escrita    → 'escreva' '(' expr ')' ';'
se         → 'se' '(' cond ')' bloco
enquanto   → 'enquanto' '(' cond ')' bloco
bloco      → '{' lista_cmd '}'
cond       → expr op_rel expr
op_rel     → '>' | '<' | '=='
expr       → termo expr'
expr'      → '+' termo expr' | '-' termo expr' | ε
termo      → fator termo'
termo'     → '*' fator termo' | '/' fator termo' | ε
fator      → NUM | ID | '(' expr ')'
```

A produção de `cmd` é escolhida pelo token atual: `inteiro` leva a `decl`, `ID` a `atrib`, `escreva` a `escrita`, `se` a `se` e `enquanto` a `enquanto`. A separação entre `expr`, `termo` e `fator` faz `*` e `/` serem calculados antes de `+` e `-`.

## Regras semânticas

A verificação usa uma tabela de símbolos (vetor de nome e valor) e duas regras:

| Regra | Exemplo rejeitado | Mensagem |
| --- | --- | --- |
| S1. Declaração duplicada | `inteiro x; inteiro x;` | `Erro semantico (linha N): variavel 'x' ja declarada` |
| S2. Variável não declarada | `y = 5;` sem `inteiro y;` antes | `Erro semantico (linha N): variavel 'y' nao declarada` |

Na execução também é verificada a divisão por zero.

Erro sintático e erro semântico são diferentes. No erro sintático, a forma do comando está errada: em `x = ;`, nenhuma produção de `fator` começa com `;`. No erro semântico, a forma está certa, mas o significado não: `y = x + 2;` segue a produção `atrib → ID '=' expr ';'`, mas `y` nunca foi declarada. A gramática não detecta o segundo caso, porque não guarda o que já foi declarado; quem guarda é a tabela de símbolos.

## Execução em duas passagens

O parser percorre a lista de tokens duas vezes. Na primeira passagem, confere a gramática e as regras S1 e S2, sem calcular nada. Se não houver erro, a segunda passagem volta ao primeiro token e executa o programa. O `se` com condição falsa percorre o bloco sem executar, só para pular os tokens; o `enquanto` guarda a posição da condição e volta para ela a cada repetição.

## Testes realizados

Cada arquivo de `testes/` foi executado, e a saída completa está no arquivo de mesmo nome em `saidas/`.

| Teste | Fase | Resultado obtido |
| --- | --- | --- |
| `valido1.mpt` | todas | `25` e `5` |
| `valido2.mpt` (fatorial de 5) | todas | `120` |
| `valido3.mpt` (soma dos pares de 1 a 10) | todas | `30` |
| `erro_lexico.mpt` | léxica | `Erro lexico (linha 2): caractere '@' invalido` |
| `erro_id_longo.mpt` | léxica | `Erro lexico (linha 2): identificador com mais de 31 caracteres` |
| `erro_numero_grande.mpt` | léxica | `Erro lexico (linha 2): numero '99999999999' excede o limite de 2147483647` |
| `erro_sintatico1.mpt` | sintática | `Erro sintatico (linha 2): esperado expressao, encontrado ';'` |
| `erro_sintatico2.mpt` | sintática | `Erro sintatico (linha 2): esperado ';', encontrado 'x'` |
| `erro_sintatico3.mpt` | sintática | `Erro sintatico (linha 2): esperado ')', encontrado '{'` |
| `erro_semantico1.mpt` | semântica (S2) | `Erro semantico (linha 3): variavel 'y' nao declarada` |
| `erro_semantico2.mpt` | semântica (S1) | `Erro semantico (linha 2): variavel 'x' ja declarada` |
| `erro_execucao.mpt` | execução | `Erro de execucao (linha 2): divisao por zero` |
| `nao_existe.mpt` (arquivo inexistente) | leitura | `Erro: nao foi possivel abrir o arquivo 'testes\nao_existe.mpt'` |

Todos os resultados conferem com os esperados na especificação.

Em `erro_sintatico2.mpt`, o `;` falta na linha 1, mas o erro é informado na linha 2: o analisador só percebe a falta quando encontra o próximo token (`x`), que já está na linha 2.

`erro_semantico1.mpt` é o caso de entrada sintaticamente válida rejeitada pela verificação semântica:

```
inteiro x;
x = 1;
y = x + 2;    # sintaxe correta, mas y nunca foi declarada
escreva(y);
```
