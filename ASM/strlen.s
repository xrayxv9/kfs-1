section .text

global strlen

strlen:
	push	ebp
	mov		ebp, esp
	mov		eax, [ebp+8]

.loop:						; calling it .loop so that it a local thing
	cmp		byte [eax], 0	; Checking if the rax is currently on the 0x0 (NULL)
	je		.return			; I call the return the return function to stop everything once on the null byte
	inc		eax				; (*str)++
	jne		.loop			; go back to the begining of the label '.loop'

.return:
	sub		eax, [ebp + 8]		; watching how many chars I have gone through
	pop		ebp
	ret
