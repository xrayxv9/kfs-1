section .text

global bzero

bzero:
	push	ebp
	mov		ebp, esp
	
	push	edi

	mov		edi, [ebp + 8]
	mov		ecx, [ebp + 12]
	xor		eax, eax

	test	ecx, ecx
	jz		.end

	cld
	rep		stosb

	.end:
	pop		edi
	pop		ebp
	ret


