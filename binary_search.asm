section .note.GNU-stack

section .text
global binary_search_asm

binary_search_asm:
    mov     r8d, 0              ; left = 0
    mov     r9d, esi            ; right = size
    dec     r9d 		; right = size - 1

.loop:
    cmp     r8d, r9d		; while left <= right
    jg      .not_found

    mov     eax, r8d		; mid = left
    add     eax, r9d		; mid = left + right
    shr     eax, 1              ; mid = (left + right) / 2

    mov     r10, rdi		; copy адрес массива
    movsxd  r11, eax		; расширяем индекс до 64, тк адресс массива 64
    shl     r11, 2              ; чтобы обратиться к arr[mid], нужно сместить адрес массива на кол-во байт
    add     r10, r11		; 
    mov     r11d, dword [r10]   ; arr[mid]

    cmp     r11d, edx		; arr[mid] == item
    je      .found		; True - .found
    jl      .right_side		; arr[mid] < item

    mov     r9d, eax		; arr[mid] > item
    dec     r9d			; right = mid - 1
    jmp     .loop		; в начало

.right_side:
    mov     r8d, eax		; правая половина
    inc     r8d
    jmp     .loop

.found:
    ret				; idx mid

.not_found:
    mov     eax, -1		; if not fnd ret -1
    ret
