#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

/* Libera a operação anterior e reinicia o estado de desfazer. */
static void limpar_undo(Editor *e)
{
    if (e->ultima.tipo == OP_REMOCAO && e->ultima.no != NULL)
        free(e->ultima.no);
    e->ultima.tipo = OP_NENHUMA;
    e->ultima.no = NULL;
    e->ultima.anterior = NULL;
}

/* Troca uma linha com a linha imediatamente seguinte. */
static void trocar_adjacentes(Editor *e, Linha *a)
{
    Linha *b = a->prox;
    Linha *antes = a->ant;
    Linha *depois = b->prox;

    if (antes != NULL) antes->prox = b;
    else               e->inicio = b;
    b->ant = antes;
    b->prox = a;
    a->ant = b;
    a->prox = depois;
    if (depois != NULL) depois->ant = a;
    else                e->fim = a;
}

/* Cria um editor vazio. */
Editor *editor_criar(void)
{
    return (Editor *) calloc(1, sizeof(Editor));
}

/* Libera todas as linhas e o próprio editor. */
void editor_liberar(Editor *e)
{
    Linha *p, *seg;

    if (e == NULL) return;
    limpar_undo(e);
    for (p = e->inicio; p != NULL; p = seg) {
        seg = p->prox;
        free(p);
    }
    free(e);
}

/* Verifica se o editor não possui linhas. */
int editor_vazio(const Editor *e)
{
    return e == NULL || e->total == 0;
}

/* Retorna a quantidade de linhas do documento. */
int editor_total(const Editor *e)
{
    return e == NULL ? 0 : e->total;
}

/* Retorna o texto da linha atualmente selecionada. */
const char *editor_texto_atual(const Editor *e)
{
    if (e == NULL || e->cursor == NULL) return NULL;
    return e->cursor->texto;
}

/* Imprime as linhas do documento e marca o cursor. */
void editor_imprimir(const Editor *e)
{
    const Linha *p;
    int n = 1;

    if (editor_vazio(e)) {
        printf("(documento vazio)\n");
        return;
    }
    for (p = e->inicio; p != NULL; p = p->prox, n++)
        printf("%c %3d | %s\n", p == e->cursor ? '>' : ' ', n, p->texto);
}

/* Insere uma nova linha imediatamente antes do cursor. */
int editor_inserir_antes(Editor *e, const char *texto)
{
    Linha *novo, *p;

    if (e == NULL || texto == NULL) return -1;

    novo = (Linha *) malloc(sizeof(Linha));
    if (novo == NULL) return -1;
    strncpy(novo->texto, texto, MAX_TEXTO - 1);
    novo->texto[MAX_TEXTO - 1] = '\0';

    p = e->cursor;
    if (p == NULL) {
        novo->ant = NULL;
        novo->prox = NULL;
        e->inicio = novo;
        e->fim = novo;
    } else {
        novo->prox = p;
        novo->ant = p->ant;
        if (p->ant != NULL)
            p->ant->prox = novo;
        else
            e->inicio = novo;
        p->ant = novo;
    }
    e->cursor = novo;
    e->total++;
    limpar_undo(e);
    e->ultima.tipo = OP_INSERCAO;
    e->ultima.no = novo;
    return 0;
}

/* Insere uma nova linha imediatamente depois do cursor. */
int editor_inserir_depois(Editor *e, const char *texto)
{
    Linha *novo, *p;

    if (e == NULL || texto == NULL) return -1;

    novo = (Linha *) malloc(sizeof(Linha));
    if (novo == NULL) return -1;
    strncpy(novo->texto, texto, MAX_TEXTO - 1);
    novo->texto[MAX_TEXTO - 1] = '\0';

    p = e->cursor;
    if (p == NULL) {
        novo->ant = NULL;
        novo->prox = NULL;
        e->inicio = novo;
        e->fim = novo;
    } else {
        novo->ant = p;
        novo->prox = p->prox;
        if (p->prox != NULL)
            p->prox->ant = novo;
        else
            e->fim = novo;
        p->prox = novo;
    }
    e->cursor = novo;
    e->total++;
    limpar_undo(e);
    e->ultima.tipo = OP_INSERCAO;
    e->ultima.no = novo;
    return 0;
}

/* Move o cursor para a linha anterior. */
int editor_mover_cima(Editor *e)
{
    if (e == NULL || e->cursor == NULL || e->cursor->ant == NULL) return -1;

    e->cursor = e->cursor->ant;
    return 0;
}

/* Move o cursor para a linha seguinte. */
int editor_mover_baixo(Editor *e)
{
    if (e == NULL || e->cursor == NULL || e->cursor->prox == NULL) return -1;

    e->cursor = e->cursor->prox;
    return 0;
}

/* Remove a linha atual e reposiciona o cursor. */
int editor_apagar(Editor *e)
{
    Linha *p, *anterior;

    if (e == NULL || e->cursor == NULL) return -1;

    p = e->cursor;
    anterior = p->ant;

    if (p->ant != NULL) p->ant->prox = p->prox;
    else                e->inicio = p->prox;
    if (p->prox != NULL) p->prox->ant = p->ant;
    else                 e->fim = p->ant;

    e->cursor = (p->prox != NULL) ? p->prox : p->ant;
    e->total--;

    p->ant = NULL;
    p->prox = NULL;
    limpar_undo(e);
    e->ultima.tipo = OP_REMOCAO;
    e->ultima.no = p;
    e->ultima.anterior = anterior;
    return 0;
}

/* Substitui o texto da linha atual. */
int editor_editar(Editor *e, const char *texto)
{
    if (e == NULL || e->cursor == NULL || texto == NULL) return -1;

    strncpy(e->cursor->texto, texto, MAX_TEXTO - 1);
    e->cursor->texto[MAX_TEXTO - 1] = '\0';
    return 0;
}

/* Duplica a linha atual logo depois dela. */
int editor_duplicar(Editor *e)
{
    if (e == NULL || e->cursor == NULL) return -1;

    return editor_inserir_depois(e, e->cursor->texto);
}

/* Troca a linha atual com a linha seguinte. */
int editor_trocar_com_seguinte(Editor *e)
{
    if (e == NULL || e->cursor == NULL || e->cursor->prox == NULL) return -1;

    trocar_adjacentes(e, e->cursor);
    limpar_undo(e);
    return 0;
}

/* Troca a linha atual com a linha anterior. */
int editor_trocar_com_anterior(Editor *e)
{
    if (e == NULL || e->cursor == NULL || e->cursor->ant == NULL) return -1;

    trocar_adjacentes(e, e->cursor->ant);
    limpar_undo(e);
    return 0;
}

/* Desfaz a última inserção ou remoção realizada. */
int editor_desfazer(Editor *e)
{
    Linha *p, *anterior;

    if (e == NULL) return -1;

    if (e->ultima.tipo == OP_INSERCAO) {
        p = e->ultima.no;
        if (p->ant != NULL) p->ant->prox = p->prox;
        else                e->inicio = p->prox;
        if (p->prox != NULL) p->prox->ant = p->ant;
        else                 e->fim = p->ant;
        e->cursor = (p->prox != NULL) ? p->prox : p->ant;
        e->total--;
        free(p);
        e->ultima.tipo = OP_NENHUMA;
        e->ultima.no = NULL;
        e->ultima.anterior = NULL;
        return 0;
    }

    if (e->ultima.tipo == OP_REMOCAO) {
        p = e->ultima.no;
        anterior = e->ultima.anterior;
        if (anterior == NULL) {
            p->ant = NULL;
            p->prox = e->inicio;
            if (e->inicio != NULL) e->inicio->ant = p;
            else                   e->fim = p;
            e->inicio = p;
        } else {
            p->ant = anterior;
            p->prox = anterior->prox;
            if (anterior->prox != NULL) anterior->prox->ant = p;
            else                        e->fim = p;
            anterior->prox = p;
        }
        e->cursor = p;
        e->total++;
        e->ultima.tipo = OP_NENHUMA;
        e->ultima.no = NULL;
        e->ultima.anterior = NULL;
        return 0;
    }

    return -1;
}
