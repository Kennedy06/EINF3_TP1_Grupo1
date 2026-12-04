#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "../include/lista.h"

/* Programa de teste do TAD. Compilar com lista.c (NAO com main.c). */

static int total_checks = 0, falhas = 0;

#define CHECK(cond) do { \
    total_checks++; \
    if (!(cond)) { falhas++; printf("  FALHOU (linha %d): %s\n", __LINE__, #cond); } \
} while (0)

/* texto da linha na posicao i (0 = primeira) */
static const char *no_pos(const Editor *e, int i)
{
    const Linha *p = e->inicio;
    while (p != NULL && i-- > 0) p = p->prox;
    return p ? p->texto : "<sem linha>";
}

/* posicao do cursor (0 = primeira), -1 se NULL ou fora da lista */
static int cursor_pos(const Editor *e)
{
    const Linha *p;
    int i = 0;
    if (e->cursor == NULL) return -1;
    for (p = e->inicio; p != NULL; p = p->prox, i++)
        if (p == e->cursor) return i;
    return -1;
}

/* verifica as ligacoes: ant/prox coerentes, inicio/fim certos, total certo */
static int consistente(const Editor *e)
{
    const Linha *p;
    int n = 0;

    if (e->inicio == NULL)
        return e->fim == NULL && e->total == 0 && e->cursor == NULL;
    if (e->inicio->ant != NULL || e->fim == NULL || e->fim->prox != NULL) return 0;
    for (p = e->inicio; p != NULL; p = p->prox) {
        n++;
        if (p->prox != NULL && p->prox->ant != p) return 0;
        if (p->prox == NULL && p != e->fim) return 0;
    }
    return n == e->total && cursor_pos(e) >= 0;
}

/* igual(e, 3, "A", "B", "C"): lista tem exatamente estas linhas, por ordem, e esta consistente */
static int igual(const Editor *e, int n, ...)
{
    va_list ap;
    int i, ok = (e->total == n) && consistente(e);

    va_start(ap, n);
    for (i = 0; i < n; i++) {
        const char *esperado = va_arg(ap, const char *);
        if (strcmp(no_pos(e, i), esperado) != 0) ok = 0;
    }
    va_end(ap);
    return ok;
}

static const char *txt_cursor(const Editor *e)
{
    const char *t = editor_texto_atual(e);
    return t ? t : "<NULL>";
}

int main(void)
{
    Editor *e = editor_criar();

    if (e == NULL) { printf("editor_criar falhou\n"); return 1; }

    printf("1) lista vazia\n");
    CHECK(editor_vazio(e));
    CHECK(editor_total(e) == 0);
    CHECK(editor_texto_atual(e) == NULL);
    CHECK(editor_mover_cima(e) == -1);
    CHECK(editor_mover_baixo(e) == -1);
    CHECK(editor_apagar(e) == -1);
    CHECK(editor_editar(e, "x") == -1);
    CHECK(editor_duplicar(e) == -1);
    CHECK(editor_desfazer(e) == -1);

    printf("2) inserir em lista vazia\n");
    CHECK(editor_inserir_depois(e, "A") == 0);
    CHECK(igual(e, 1, "A"));
    CHECK(strcmp(txt_cursor(e), "A") == 0);

    printf("3) inserir depois / antes\n");
    CHECK(editor_inserir_depois(e, "B") == 0);
    CHECK(editor_inserir_depois(e, "C") == 0);
    CHECK(igual(e, 3, "A", "B", "C"));
    CHECK(strcmp(txt_cursor(e), "C") == 0);
    CHECK(editor_inserir_antes(e, "X") == 0);          /* antes de C */
    CHECK(igual(e, 4, "A", "B", "X", "C"));
    CHECK(strcmp(txt_cursor(e), "X") == 0);

    printf("4) inserir antes da primeira linha\n");
    CHECK(editor_mover_cima(e) == 0 && editor_mover_cima(e) == 0);   /* cursor em A */
    CHECK(editor_inserir_antes(e, "P") == 0);
    CHECK(igual(e, 5, "P", "A", "B", "X", "C"));
    CHECK(e->inicio != NULL && strcmp(e->inicio->texto, "P") == 0);

    printf("5) mover cima / baixo e limites\n");
    CHECK(editor_mover_cima(e) == -1);                  /* ja esta em P */
    CHECK(strcmp(txt_cursor(e), "P") == 0);
    CHECK(editor_mover_baixo(e) == 0 && strcmp(txt_cursor(e), "A") == 0);
    CHECK(editor_mover_baixo(e) == 0 && editor_mover_baixo(e) == 0);
    CHECK(editor_mover_baixo(e) == 0 && strcmp(txt_cursor(e), "C") == 0);
    CHECK(editor_mover_baixo(e) == -1);                 /* ultima linha */
    CHECK(strcmp(txt_cursor(e), "C") == 0);

    printf("6) editar\n");
    CHECK(editor_editar(e, "Z") == 0);
    CHECK(igual(e, 5, "P", "A", "B", "X", "Z"));
    CHECK(strcmp(txt_cursor(e), "Z") == 0);

    printf("7) duplicar\n");
    CHECK(editor_duplicar(e) == 0);
    CHECK(igual(e, 6, "P", "A", "B", "X", "Z", "Z"));
    CHECK(cursor_pos(e) == 5);

    printf("8) trocar linhas adjacentes\n");
    CHECK(editor_trocar_com_seguinte(e) == -1);         /* cursor na ultima */
    CHECK(editor_mover_cima(e) == 0 && editor_mover_cima(e) == 0
          && editor_mover_cima(e) == 0 && editor_mover_cima(e) == 0);   /* cursor em A */
    CHECK(strcmp(txt_cursor(e), "A") == 0);
    CHECK(editor_trocar_com_seguinte(e) == 0);          /* P A B ... -> P B A ... */
    CHECK(igual(e, 6, "P", "B", "A", "X", "Z", "Z"));
    CHECK(strcmp(txt_cursor(e), "A") == 0 && cursor_pos(e) == 2);
    CHECK(editor_trocar_com_anterior(e) == 0);          /* volta atras */
    CHECK(igual(e, 6, "P", "A", "B", "X", "Z", "Z"));
    CHECK(strcmp(txt_cursor(e), "A") == 0 && cursor_pos(e) == 1);
    CHECK(editor_trocar_com_anterior(e) == 0);          /* A passa a ser a primeira */
    CHECK(igual(e, 6, "A", "P", "B", "X", "Z", "Z"));
    CHECK(e->inicio != NULL && strcmp(e->inicio->texto, "A") == 0);
    CHECK(editor_trocar_com_anterior(e) == -1);
    CHECK(editor_desfazer(e) == -1);                    /* trocar limpa o undo */

    printf("9) apagar: primeira, meio, ultima\n");
    CHECK(editor_apagar(e) == 0);                       /* apaga A (inicio) */
    CHECK(igual(e, 5, "P", "B", "X", "Z", "Z"));
    CHECK(strcmp(txt_cursor(e), "P") == 0);             /* cursor vai para o seguinte */
    CHECK(editor_mover_baixo(e) == 0 && editor_mover_baixo(e) == 0);   /* cursor em X */
    CHECK(editor_apagar(e) == 0);                       /* apaga X (meio) */
    CHECK(igual(e, 4, "P", "B", "Z", "Z"));
    CHECK(strcmp(txt_cursor(e), "Z") == 0 && cursor_pos(e) == 2);
    CHECK(editor_mover_baixo(e) == 0);                  /* cursor na ultima */
    CHECK(editor_apagar(e) == 0);                       /* apaga a ultima */
    CHECK(igual(e, 3, "P", "B", "Z"));
    CHECK(cursor_pos(e) == 2);                          /* cursor vai para a anterior */

    printf("10) desfazer remocao\n");
    CHECK(editor_desfazer(e) == 0);
    CHECK(igual(e, 4, "P", "B", "Z", "Z"));
    CHECK(cursor_pos(e) == 3);                          /* cursor na linha restaurada */
    CHECK(editor_desfazer(e) == -1);                    /* so ha um nivel */

    printf("11) desfazer insercao\n");
    CHECK(editor_inserir_depois(e, "N") == 0);
    CHECK(igual(e, 5, "P", "B", "Z", "Z", "N"));
    CHECK(editor_desfazer(e) == 0);
    CHECK(igual(e, 4, "P", "B", "Z", "Z"));
    CHECK(cursor_pos(e) == 3);
    CHECK(editor_desfazer(e) == -1);

    printf("12) desfazer remocao do primeiro (inicio muda e volta)\n");
    CHECK(editor_mover_cima(e) == 0 && editor_mover_cima(e) == 0
          && editor_mover_cima(e) == 0);                /* cursor em P */
    CHECK(editor_apagar(e) == 0);
    CHECK(igual(e, 3, "B", "Z", "Z"));
    CHECK(editor_desfazer(e) == 0);
    CHECK(igual(e, 4, "P", "B", "Z", "Z"));
    CHECK(e->inicio != NULL && strcmp(e->inicio->texto, "P") == 0);
    CHECK(cursor_pos(e) == 0);

    printf("13) apagar ate esvaziar e desfazer\n");
    CHECK(editor_apagar(e) == 0 && editor_apagar(e) == 0
          && editor_apagar(e) == 0 && editor_apagar(e) == 0);
    CHECK(editor_vazio(e));
    CHECK(e->cursor == NULL && e->inicio == NULL && e->fim == NULL);
    CHECK(editor_apagar(e) == -1);
    CHECK(editor_desfazer(e) == 0);                     /* repoe a ultima linha removida */
    CHECK(igual(e, 1, "Z"));

    editor_liberar(e);

    printf("\n%d verificacoes, %d falhas\n", total_checks, falhas);
    return falhas == 0 ? 0 : 1;
}
