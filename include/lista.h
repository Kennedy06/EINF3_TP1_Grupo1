#ifndef LISTA_H
#define LISTA_H

/* Tamanho máximo do texto armazenado em cada linha. */
#define MAX_TEXTO 256

/* Nó da lista duplamente encadeada que representa uma linha. */
typedef struct linha {
    char texto[MAX_TEXTO];
    struct linha *ant;
    struct linha *prox;
} Linha;

/* Tipos de operação suportados pelo mecanismo de desfazer. */
typedef enum { OP_NENHUMA, OP_INSERCAO, OP_REMOCAO } TipoOp;

/* Registro da última operação que pode ser desfeita. */
typedef struct {
    TipoOp tipo;
    Linha *no;
    Linha *anterior;
} Operacao;

/* Estado completo do editor de texto. */
typedef struct {
    Linha *inicio;
    Linha *fim;
    Linha *cursor;
    int total;
    Operacao ultima;
} Editor;

/* Criação e destruição do editor. */
Editor *editor_criar(void);
void    editor_liberar(Editor *e);

/* Consultas e impressão do conteúdo. */
int         editor_vazio(const Editor *e);
int         editor_total(const Editor *e);
const char *editor_texto_atual(const Editor *e);
void        editor_imprimir(const Editor *e);

/* Inserção de linhas em relação ao cursor. */
int editor_inserir_antes(Editor *e, const char *texto);
int editor_inserir_depois(Editor *e, const char *texto);

/* Movimentação do cursor. */
int editor_mover_cima(Editor *e);
int editor_mover_baixo(Editor *e);

/* Operações de edição. */
int editor_apagar(Editor *e);

int editor_editar(Editor *e, const char *texto);

int editor_duplicar(Editor *e);

int editor_trocar_com_seguinte(Editor *e);
int editor_trocar_com_anterior(Editor *e);

/* Desfaz a última inserção ou remoção realizada. */
int editor_desfazer(Editor *e);

#endif
