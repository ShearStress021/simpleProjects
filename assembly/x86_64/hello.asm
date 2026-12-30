
section .data:
	message dw "hello, World", 10
	len equ $ - message

section .text
	global _start

_start:
	mov eax, 1
	mov edi, 1
	mov esi, message
	mov edx, len
	syscall

	mov eax, 60
	xor edi, edi
	syscall




