#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/lista.h"

/* Liberta o no destacado de uma remocao anterior e limpa o registo de undo.
 * Chamar antes de registar uma nova insercao/remocao em e->ultima. */
static void limpar_undo(Editor *e)
{
    if (e->ultima.tipo == OP_REMOCAO && e->ultima.no != NULL)
        free(e->ultima.no);
    e->ultima.tipo = OP_NENHUMA;
    e->ultima.no = NULL;
    e->ultima.anterior = NULL;
}

Editor *editor_criar(void)
{
    return (Editor *) calloc(1, sizeof(Editor));
}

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

int editor_vazio(const Editor *e)
{
    return e == NULL || e->total == 0;
}

int editor_total(const Editor *e)
{
    return e == NULL ? 0 : e->total;
}

const char *editor_texto_atual(const Editor *e)
{
    if (e == NULL || e->cursor == NULL) return NULL;
    return e->cursor->texto;
}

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

int editor_editar(Editor *e, const char *texto)
{
    if (e == NULL || e->cursor == NULL || texto == NULL) return -1;

    strncpy(e->cursor->texto, texto, MAX_TEXTO - 1);
    e->cursor->texto[MAX_TEXTO - 1] = '\0';
    return 0;
}

/* Deixa o no removido DESTACADO (ant = prox = NULL) em e->ultima.no, com
 * e->ultima.anterior = linha que estava antes (NULL se era a primeira).
 * Nao faz free: e o editor_desfazer que o repoe. */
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

/* O que falta da vossa parte */

int editor_inserir_depois(Editor *e, const char *texto)
{
    /* Espelho do editor_inserir_antes: se p->prox == NULL, o novo passa a e->fim. */
    (void) e; (void) texto;
    return -1;
}

int editor_mover_cima(Editor *e)
{
    /* -1 se nao ha linha acima. */
    (void) e;
    return -1;
}

int editor_mover_baixo(Editor *e)
{
    /* -1 se nao ha linha abaixo. */
    (void) e;
    return -1;
}

int editor_duplicar(Editor *e)
{
    /* Pode reutilizar editor_inserir_depois com o texto do cursor. */
    (void) e;
    return -1;
}

int editor_trocar_com_seguinte(Editor *e)
{
    /* Cursor acompanha a linha (ver lista.h). Cuidado com inicio/fim. Chamar limpar_undo(e). */
    (void) e;
    return -1;
}

int editor_trocar_com_anterior(Editor *e)
{
    /* Simetrico do anterior. */
    (void) e;
    return -1;
}

int editor_desfazer(Editor *e)
{
    /* OP_INSERCAO: retirar e->ultima.no da lista e liberta-lo; cursor como no apagar.
     * OP_REMOCAO : religar e->ultima.no a seguir a e->ultima.anterior (ou no inicio).
     * No fim, e->ultima fica OP_NENHUMA. -1 se nao ha nada a desfazer. */
    (void) e;
    return -1;
}
