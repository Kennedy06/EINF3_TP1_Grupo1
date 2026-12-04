# EINF3_TP1_Grupo1 - Mini-editor de texto (Estrutura de Dados I)

Trabalho pratico 1: editor de texto com lista duplamente ligada (cada no = uma linha).

## Grupo
- Elemento 1: Kennedy Buale - 20251968
- Elemento 2: Joaquim Mucuateno - 20262096
- Elemento 3: (nome, n.o de matricula)

## Ficheiros
- `include/lista.h` - interface do TAD Editor
- `src/lista.c` - implementacao do TAD Editor (lista duplamente ligada + cursor + undo)
- `src/main.c` - programa principal (menu interativo)
- `src/teste.c` - programa de teste do TAD

## Compilar e executar (Windows, gcc)
    gcc -g -Wall -Wextra src/main.c src/lista.c -Iinclude -o editor.exe
    gcc -g -Wall -Wextra src/teste.c src/lista.c -Iinclude -o teste.exe
    .\teste.exe
    .\editor.exe

(`main.c` e `teste.c` tem cada um o seu `main`: nunca se compilam juntos.)
