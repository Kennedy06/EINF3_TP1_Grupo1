# EINF3_TP1_Grupo1 - Mini-editor de texto (Estrutura de Dados I)


Trabalho pratico 1: editor de texto com lista duplamente ligada (cada no = uma linha).


## Grupo
- Elemento 1: Kennedy Buale - 20251968
- Elemento 2: Joaquim Mucuateno - 20252096
- Elemento 3: Armando António - 20250405


## Ficheiros
- `lista.h` / `lista.c` - TAD Editor (lista duplamente ligada + cursor + undo)
- `main.c` - programa principal (menu interativo)
- `teste.c` - programa de teste do TAD


## Compilação
gcc -Iinclude src/main.c src/lista.c -o editor.exe
gcc -Iinclude src/teste.c src/lista.c -o teste.exe

