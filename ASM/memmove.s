section .text
global memmove

memmove:
	push	ebp	
	mov		ebp, esp

    push	esi
    push	edi

    mov		edi, [ebp + 8]		; dst
    mov		esi, [ebp + 12]		; src
    mov		ecx, [ebp + 16]		; n
    mov		eax, edi			; return value
    cld							; inc edi and esi

    test	ecx, ecx			; checks that n is not 0
    jz		.done

    cmp		edi, esi			; check if copy forward or backward
    jbe		.forward			; dst <= src : copy forward

    lea		esi, [esi + ecx - 1]	; lea is used to handle memory addresses not values
    lea		edi, [edi + ecx - 1]
    std
    rep		movsb				; copy the data ecx times backward
    cld							; tell it which way to copy (how to go forward in memory)
    jmp		.done

.forward:
    rep		movsb				; goes forward

.done:
    pop		edi
    pop		esi
	pop		ebp
    ret
