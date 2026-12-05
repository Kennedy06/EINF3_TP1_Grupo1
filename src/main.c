#include <stdio.h>
#include <string.h>
#include "lista.h"

/* Lê uma linha do teclado e remove o caractere de nova linha. */
static void ler_linha(const char *pergunta, char *dest, size_t tam)
{
    printf("%s", pergunta);
    if (fgets(dest, (int) tam, stdin) == NULL) {
        dest[0] = '\0';
        return;
    }
    dest[strcspn(dest, "\n")] = '\0';
}

/* Apresenta as opções disponíveis no editor. */
static void menu(void)
{
    printf("\n--- Mini-editor ---\n");
    printf(" 1 Inserir antes    2 Inserir depois\n");
    printf(" 3 Mover cima       4 Mover baixo\n");
    printf(" 5 Apagar linha     6 Editar linha\n");
    printf(" 7 Duplicar         8 Trocar com seguinte   9 Trocar com anterior\n");
    printf("10 Desfazer         0 Sair\n");
}

/* Ponto de entrada do programa do editor. */
int main(void)
{
    Editor *e = editor_criar();
    char buf[MAX_TEXTO];
    char entrada[32];
    int opcao, r;

    if (e == NULL) {
        printf("Erro de alocacao.\n");
        return 1;
    }

    do {
        printf("\n");
        editor_imprimir(e);
        menu();
        ler_linha("Opcao: ", entrada, sizeof entrada);
        if (sscanf(entrada, "%d", &opcao) != 1) opcao = -1;

        r = 0;
        switch (opcao) {
            case 1:
                ler_linha("Texto: ", buf, sizeof buf);
                r = editor_inserir_antes(e, buf);
                break;
            case 2:
                ler_linha("Texto: ", buf, sizeof buf);
                r = editor_inserir_depois(e, buf);
                break;
            case 3:  r = editor_mover_cima(e);          break;
            case 4:  r = editor_mover_baixo(e);         break;
            case 5:  r = editor_apagar(e);              break;
            case 6:
                ler_linha("Novo texto: ", buf, sizeof buf);
                r = editor_editar(e, buf);
                break;
            case 7:  r = editor_duplicar(e);            break;
            case 8:  r = editor_trocar_com_seguinte(e); break;
            case 9:  r = editor_trocar_com_anterior(e); break;
            case 10: r = editor_desfazer(e);            break;
            case 0:  break;
            default: printf("Opcao invalida.\n");       break;
        }
        if (r != 0) printf("Operacao nao realizada.\n");
    } while (opcao != 0);

    editor_liberar(e);
    return 0;
}
