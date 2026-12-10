section .text

global strcmp

strcmp:
    push ebp
    mov  ebp, esp
    push esi
    push edi

    mov  esi, [ebp + 8]     ; s1
    mov  edi, [ebp + 12]    ; s2

.loop:
    movzx eax, byte [esi]
    movzx ecx, byte [edi]
    cmp   eax, ecx
    jne   .done
    test  eax, eax
    je    .done

    inc esi
    inc edi
    jmp .loop

.done:
    sub eax, ecx 
    pop edi
    pop esi
    pop ebp
    ret
