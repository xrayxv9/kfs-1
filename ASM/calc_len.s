section .text

global calc_len

calc_len:
	push	ebp
	mov		ebp, esp	; stack frame
	
	push	edi
	push	esi

	mov		edi, [ebp + 8]
	mov		esi, 0		; int i
	cmp		edi, 0
	jg		.loop
	inc		esi
	imul	edi, -1
	.loop:
    cmp     edi, 10
    jl      .end
    inc     esi
    mov     eax, edi
    xor     edx, edx
    mov     ecx, 10
    div     ecx
    mov     edi, eax
	jmp		.loop		; jumps back to the loop

	.end:
	inc		esi			; 'last number' space
	inc		esi			; '\0' space
    mov     eax, esi
    pop     esi
    pop     edi
    pop     ebp
	ret
