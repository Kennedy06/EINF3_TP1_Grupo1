#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

/* ====================================================================
 *  PRONTO (ciclo de vida e consulta) - serve de modelo de estilo
 * ==================================================================== */

/* Esquece o registo de undo. Se era uma REMOCAO, o no destacado tem de ser
 * libertado aqui, senao ninguem o liberta mais (fuga de memoria). */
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
    /* calloc poe tudo a zero: ponteiros a NULL, total 0, tipo OP_NENHUMA */
    return (Editor *) calloc(1, sizeof(Editor));
}

void editor_liberar(Editor *e)
{
    Linha *p, *seg;

    if (e == NULL) return;
    limpar_undo(e);
    for (p = e->inicio; p != NULL; p = seg) {
        seg = p->prox;          /* guardar o seguinte ANTES de libertar p */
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

/* ====================================================================
 *  POR IMPLEMENTAR - cada funcao devolve -1 enquanto estiver como esta.
 *  Corram o teste.c: cada CHECK que passa a verde e um passo certo.
 *
 *  Antes de cada insercao/remocao nova, chamem limpar_undo(e) e so depois
 *  registem a nova operacao em e->ultima.
 * ==================================================================== */

int editor_inserir_depois(Editor *e, const char *texto)
{
    /* TODO
     * 1. validar e / texto
     * 2. malloc de um Linha; se falhar -> return -1
     * 3. copiar o texto (strncpy + terminar com '\0' em MAX_TEXTO-1)
     * 4. caso lista VAZIA: novo e inicio, fim e cursor; ant = prox = NULL
     * 5. caso geral (p = e->cursor): as 4 ligacoes, pela ordem certa
     *      novo->ant = p;  novo->prox = p->prox;
     *      se p->prox != NULL: p->prox->ant = novo;  senao: e->fim = novo;
     *      p->prox = novo;   (por ultimo!)
     * 6. cursor = novo; total++; limpar_undo + registar OP_INSERCAO
     */
    (void) e; (void) texto;
    return -1;
}

int editor_inserir_antes(Editor *e, const char *texto)
{
    /* TODO - espelho do inserir_depois (exercicio 1 que ja fizeste):
     * se o cursor era o inicio, o novo passa a ser e->inicio. */
    (void) e; (void) texto;
    return -1;
}

int editor_mover_cima(Editor *e)
{
    /* TODO - sem linha acima (lista vazia ou cursor no inicio) -> -1 */
    (void) e;
    return -1;
}

int editor_mover_baixo(Editor *e)
{
    /* TODO - sem linha abaixo -> -1 */
    (void) e;
    return -1;
}

int editor_apagar(Editor *e)
{
    /* TODO - os 4 casos do 'retira' da Aula 9, agora com inicio E fim:
     *   lista vazia | era o inicio | era o fim | meio
     * - nao fazer free aqui: o no fica DESTACADO em e->ultima.no (OP_REMOCAO)
     *   guardar tambem e->ultima.anterior (p->ant) ANTES de religar
     * - destacar: p->ant = p->prox = NULL depois de guardar o que precisas
     * - novo cursor: seguinte; se nao existe, anterior; se nao existe, NULL
     * - total-- ; limpar_undo(e) ANTES de registar a nova operacao */
    (void) e;
    return -1;
}

int editor_editar(Editor *e, const char *texto)
{
    /* TODO - nao ha ciclo: o cursor ja aponta para a linha. -1 se vazia. */
    (void) e; (void) texto;
    return -1;
}

int editor_duplicar(Editor *e)
{
    /* TODO - pensem se da para reutilizar o editor_inserir_depois */
    (void) e;
    return -1;
}

int editor_trocar_com_seguinte(Editor *e)
{
    /* TODO - decisao do grupo: trocar os NOS (religar ponteiros, melhor treino)
     * ou so trocar o texto. Se religarem, cuidado com inicio/fim.
     * O cursor acompanha a linha atual (ver lista.h). limpar_undo(e). */
    (void) e;
    return -1;
}

int editor_trocar_com_anterior(Editor *e)
{
    /* TODO - simetrico. Dica: e uma troca "do anterior com o atual". */
    (void) e;
    return -1;
}

int editor_desfazer(Editor *e)
{
    /* TODO
     * OP_NENHUMA  -> -1
     * OP_INSERCAO -> retirar e->ultima.no da lista (e libertar), regra do cursor do apagar
     * OP_REMOCAO  -> religar e->ultima.no depois de e->ultima.anterior (ou no inicio)
     * no fim, e->ultima fica OP_NENHUMA (sem free do no restaurado: voltou a lista) */
    (void) e;
    return -1;
}
