#ifndef LISTA_H
#define LISTA_H

/*
 * TAD Editor de texto: lista duplamente ligada em que cada no e uma linha.
 *
 * Convencoes (o grupo deve respeita-las, o teste.c assume-as):
 *  - Funcoes que podem falhar devolvem 0 (sucesso) ou -1 (falha).
 *  - O cursor e um ponteiro para o no da linha atual (NULL se a lista esta vazia).
 *  - O estado do editor vive todo na struct Editor: as funcoes recebem Editor *e
 *    e alteram-no por la (inicio, fim, cursor e total nunca se perdem).
 */

#define MAX_TEXTO 256

typedef struct linha {
    char texto[MAX_TEXTO];
    struct linha *ant;    /* NULL na primeira linha */
    struct linha *prox;   /* NULL na ultima linha   */
} Linha;

/* Registo da ultima operacao de insercao ou remocao (para o undo) */
typedef enum { OP_NENHUMA, OP_INSERCAO, OP_REMOCAO } TipoOp;

typedef struct {
    TipoOp tipo;
    Linha *no;        /* INSERCAO: no inserido (continua na lista)
                         REMOCAO : no removido (fica DESTACADO, nao libertado) */
    Linha *anterior;  /* REMOCAO : no que estava antes do removido (NULL se era o primeiro) */
} Operacao;

typedef struct {
    Linha *inicio;
    Linha *fim;
    Linha *cursor;
    int total;
    Operacao ultima;
} Editor;

/* ---------- Ciclo de vida ---------- */
Editor *editor_criar(void);            /* editor vazio; NULL se falhar o malloc */
void    editor_liberar(Editor *e);     /* liberta todas as linhas, o no do undo e o editor */

/* ---------- Consulta ---------- */
int         editor_vazio(const Editor *e);          /* 1 se nao ha linhas, 0 caso contrario */
int         editor_total(const Editor *e);          /* numero de linhas */
const char *editor_texto_atual(const Editor *e);    /* texto da linha atual, ou NULL se vazio */
void        editor_imprimir(const Editor *e);       /* mostra o documento, marcando o cursor com '>' */

/* ---------- Operacoes pedidas no enunciado ---------- */

/* Insere uma linha nova antes/depois do cursor. O cursor passa a ser a linha nova.
 * Em lista vazia ambas criam a primeira linha. Regista OP_INSERCAO. */
int editor_inserir_antes(Editor *e, const char *texto);
int editor_inserir_depois(Editor *e, const char *texto);

/* Move o cursor uma linha acima/abaixo. -1 se nao ha linha nessa direcao (cursor fica igual). */
int editor_mover_cima(Editor *e);
int editor_mover_baixo(Editor *e);

/* Apaga a linha atual. -1 se a lista esta vazia.
 * Cursor: passa para a linha seguinte; se a apagada era a ultima, para a anterior;
 * se era a unica, fica NULL. Regista OP_REMOCAO (o no nao e libertado ate o registo ser substituido). */
int editor_apagar(Editor *e);

/* Substitui o texto da linha atual (truncando a MAX_TEXTO-1 caracteres). -1 se vazia. */
int editor_editar(Editor *e, const char *texto);

/* Duplica a linha atual: cria logo a seguir uma copia; o cursor passa para a copia.
 * Conta como insercao (regista OP_INSERCAO). -1 se vazia. */
int editor_duplicar(Editor *e);

/* Troca a linha atual com a seguinte / anterior. O cursor ACOMPANHA a linha
 * (a linha que era a atual continua a ser a atual, agora uma posicao abaixo / acima).
 * -1 se nao ha vizinha nessa direcao. Limpa o registo de undo (a posicao guardada
 * deixaria de ser fiavel). */
int editor_trocar_com_seguinte(Editor *e);
int editor_trocar_com_anterior(Editor *e);

/* Desfaz a ultima insercao ou remocao (um unico nivel). -1 se nao ha nada a desfazer.
 *  - desfazer INSERCAO: retira (e liberta) o no inserido; o cursor segue a regra do apagar.
 *  - desfazer REMOCAO : volta a ligar o no logo a seguir a `anterior` (ou no inicio se
 *                       anterior for NULL); o cursor passa para a linha restaurada.
 * Depois de desfazer, o registo fica OP_NENHUMA. */
int editor_desfazer(Editor *e);

#endif
