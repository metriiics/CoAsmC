**rdi (destination index, указатель на место назначения массива)** - указатель на первый элемент массива arr
**esi (rsi )** - размер массива
**edx (rdx)** - таргет 

Функция `binary_search_asm` - экспортируется для вызова из С.

`left` - кладем в регистр r8d
`right` - кладется r9d

инструкция `jg` - выполняет короткий переход, если первый операнд больше второго, при операции `cmp`

```
nasm -f elf64 binary_search.asm -o binary_search.o 
gcc main.c binary_search.o `pkg-config --cflags --libs gtk4` -o binsearch
```

