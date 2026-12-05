#ifndef LISTA_H
#define LISTA_H

#define MAX_TEXTO 256

typedef struct linha {
    char texto[MAX_TEXTO];
    struct linha *ant;
    struct linha *prox;
} Linha;

typedef enum { OP_NENHUMA, OP_INSERCAO, OP_REMOCAO } TipoOp;

typedef struct {
    TipoOp tipo;
    Linha *no;
    Linha *anterior;
} Operacao;

typedef struct {
    Linha *inicio;
    Linha *fim;
    Linha *cursor;
    int total;
    Operacao ultima;
} Editor;

Editor *editor_criar(void);
void    editor_liberar(Editor *e);

int         editor_vazio(const Editor *e);
int         editor_total(const Editor *e);
const char *editor_texto_atual(const Editor *e);
void        editor_imprimir(const Editor *e);

int editor_inserir_antes(Editor *e, const char *texto);
int editor_inserir_depois(Editor *e, const char *texto);

int editor_mover_cima(Editor *e);
int editor_mover_baixo(Editor *e);

int editor_apagar(Editor *e);

int editor_editar(Editor *e, const char *texto);

int editor_duplicar(Editor *e);

int editor_trocar_com_seguinte(Editor *e);
int editor_trocar_com_anterior(Editor *e);

int editor_desfazer(Editor *e);

#endif
