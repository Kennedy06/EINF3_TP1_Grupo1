# EINF3_TP1_Grupo1 - Mini-editor de texto (Estrutura de Dados I)

Trabalho pratico 1: editor de texto com lista duplamente ligada (cada no = uma linha).

## Grupo
- Elemento 1: Kennedy Buale - 20251968
- Elemento 2: Joaquim Mucuateno - 20262096
- Elemento 3: (nome, n.o de matricula)

## Ficheiros
- `lista.h` / `lista.c` - TAD Editor (lista duplamente ligada + cursor + undo)
- `main.c` - programa principal (menu interativo)
- `teste.c` - programa de teste do TAD

## Compilar e executar (Windows, gcc)
    gcc -g -Wall -Wextra main.c lista.c -o editor.exe
    gcc -g -Wall -Wextra teste.c lista.c -o teste.exe
    .\teste.exe
    .\editor.exe

(`main.c` e `teste.c` tem cada um o seu `main`: nunca se compilam juntos.)
