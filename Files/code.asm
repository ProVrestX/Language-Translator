global main
extern print_num
section .text

main:
	push 3
	push 5
	pop r12
	pop r11
	add r11, r12
	push r11
	pop qword [x]
Start_0:
	push qword [x]
	push 5
	pop r12
	pop r11
	sub r11, r12
	push r11
	pop r10
	cmp r10, 0
	jle End_0
	push qword [x]
	push 1
	pop r12
	pop r11
	sub r11, r12
	push r11
	pop qword [x]
	push 43
	mov rax, 1
	mov rdi, 1
	mov rsi, rsp
	mov rdx, 1
	syscall
	pop rsi
	jmp Start_0
End_0:
	push qword [x]
	push 1
	pop r12
	pop r11
	sub r11, r12
	push r11
	pop qword [y]
	push qword [x]
	push qword [y]
	pop r12
	pop r11
	sub r11, r12
	push r11
	pop r10
	cmp r10, 0
	jle End_1
	push qword [y]
	pop qword [x]
End_1:

	mov rax, 0x3c
	xor rdi, rdi
	syscall

section .data

	x: dq 0
	y: dq 0
