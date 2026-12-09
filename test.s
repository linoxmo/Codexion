	.file	"test.c"
	.text
	.globl	mails
	.bss
	.align 4
	.type	mails, @object
	.size	mails, 4
mails:
	.zero	4
	.globl	mutex
	.align 32
	.type	mutex, @object
	.size	mutex, 40
mutex:
	.zero	40
	.text
	.globl	routine
	.type	routine, @function
routine:
.LFB6:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$32, %rsp
	movq	%rdi, -24(%rbp)
	movl	$0, -4(%rbp)
	jmp	.L2
.L3:
	movl	$mutex, %edi
	call	pthread_mutex_lock
	movl	mails(%rip), %eax
	addl	$1, %eax
	movl	%eax, mails(%rip)
	movl	$mutex, %edi
	call	pthread_mutex_unlock
	addl	$1, -4(%rbp)
.L2:
	cmpl	$99999999, -4(%rbp)
	jle	.L3
	movl	$0, %eax
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE6:
	.size	routine, .-routine
	.section	.rodata
.LC0:
	.string	"mails : %d \n"
	.text
	.globl	main
	.type	main, @function
main:
.LFB7:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$16, %rsp
	movl	$0, %esi
	movl	$mutex, %edi
	call	pthread_mutex_init
	leaq	-8(%rbp), %rax
	movl	$0, %ecx
	movl	$routine, %edx
	movl	$0, %esi
	movq	%rax, %rdi
	call	pthread_create
	testl	%eax, %eax
	je	.L6
	movl	$1, %eax
	jmp	.L11
.L6:
	leaq	-16(%rbp), %rax
	movl	$0, %ecx
	movl	$routine, %edx
	movl	$0, %esi
	movq	%rax, %rdi
	call	pthread_create
	testl	%eax, %eax
	je	.L8
	movl	$2, %eax
	jmp	.L11
.L8:
	movq	-8(%rbp), %rax
	movl	$0, %esi
	movq	%rax, %rdi
	call	pthread_join
	testl	%eax, %eax
	je	.L9
	movl	$3, %eax
	jmp	.L11
.L9:
	movq	-16(%rbp), %rax
	movl	$0, %esi
	movq	%rax, %rdi
	call	pthread_join
	testl	%eax, %eax
	je	.L10
	movl	$4, %eax
	jmp	.L11
.L10:
	movl	$mutex, %edi
	call	pthread_mutex_destroy
	movl	mails(%rip), %eax
	movl	%eax, %esi
	movl	$.LC0, %edi
	movl	$0, %eax
	call	printf
	movl	$0, %eax
.L11:
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE7:
	.size	main, .-main
	.ident	"GCC: (GNU) 16.2.1 20261029 (Red Hat 16.2.1-3)"
	.section	.note.GNU-stack,"",@progbits
