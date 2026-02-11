	.file	"linked_list.c"
	.text
	.p2align 4
	.globl	ioopm_link_create
	.type	ioopm_link_create, @function
ioopm_link_create:
.LFB39:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rdi, %rbp
	movl	$1, %edi
	pushq	%rbx
	.cfi_def_cfa_offset 24
	.cfi_offset 3, -24
	movq	%rsi, %rbx
	movl	$16, %esi
	subq	$8, %rsp
	.cfi_def_cfa_offset 32
	call	calloc@PLT
	movq	%rbp, (%rax)
	movq	%rbx, 8(%rax)
	addq	$8, %rsp
	.cfi_def_cfa_offset 24
	popq	%rbx
	.cfi_def_cfa_offset 16
	popq	%rbp
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE39:
	.size	ioopm_link_create, .-ioopm_link_create
	.p2align 4
	.globl	ioopm_link_destroy
	.type	ioopm_link_destroy, @function
ioopm_link_destroy:
.LFB40:
	.cfi_startproc
	endbr64
	jmp	free@PLT
	.cfi_endproc
.LFE40:
	.size	ioopm_link_destroy, .-ioopm_link_destroy
	.p2align 4
	.globl	ioopm_linked_list_create
	.type	ioopm_linked_list_create, @function
ioopm_linked_list_create:
.LFB41:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movl	$32, %esi
	movq	%rdi, %rbp
	movl	$1, %edi
	pushq	%rbx
	.cfi_def_cfa_offset 24
	.cfi_offset 3, -24
	subq	$8, %rsp
	.cfi_def_cfa_offset 32
	call	calloc@PLT
	movl	$16, %esi
	movl	$1, %edi
	movq	%rax, %rbx
	call	calloc@PLT
	movq	%rbp, 24(%rbx)
	movq	$0, (%rax)
	movq	$0, 8(%rax)
	movq	%rax, (%rbx)
	addq	$8, %rsp
	.cfi_def_cfa_offset 24
	movq	%rbx, %rax
	popq	%rbx
	.cfi_def_cfa_offset 16
	popq	%rbp
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE41:
	.size	ioopm_linked_list_create, .-ioopm_linked_list_create
	.p2align 4
	.globl	ioopm_linked_list_destroy
	.type	ioopm_linked_list_destroy, @function
ioopm_linked_list_destroy:
.LFB44:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rdi, %rbp
	pushq	%rbx
	.cfi_def_cfa_offset 24
	.cfi_offset 3, -24
	subq	$8, %rsp
	.cfi_def_cfa_offset 32
	movq	(%rdi), %rdi
	movq	8(%rdi), %rbx
	testq	%rbx, %rbx
	je	.L8
	.p2align 4,,10
	.p2align 3
.L9:
	movq	%rbx, %rdi
	movq	8(%rbx), %rbx
	call	free@PLT
	testq	%rbx, %rbx
	jne	.L9
	movq	0(%rbp), %rdi
	movq	$0, 8(%rdi)
.L8:
	call	free@PLT
	addq	$8, %rsp
	.cfi_def_cfa_offset 24
	movq	%rbp, %rdi
	popq	%rbx
	.cfi_def_cfa_offset 16
	popq	%rbp
	.cfi_def_cfa_offset 8
	jmp	free@PLT
	.cfi_endproc
.LFE44:
	.size	ioopm_linked_list_destroy, .-ioopm_linked_list_destroy
	.p2align 4
	.globl	ioopm_linked_list_append
	.type	ioopm_linked_list_append, @function
ioopm_linked_list_append:
.LFB45:
	.cfi_startproc
	endbr64
	pushq	%r12
	.cfi_def_cfa_offset 16
	.cfi_offset 12, -16
	movq	%rsi, %r12
	pushq	%rbp
	.cfi_def_cfa_offset 24
	.cfi_offset 6, -24
	movq	%rdi, %rbp
	pushq	%rbx
	.cfi_def_cfa_offset 32
	.cfi_offset 3, -32
	movq	(%rdi), %rax
	.p2align 4,,10
	.p2align 3
.L16:
	movq	%rax, %rbx
	movq	8(%rax), %rax
	testq	%rax, %rax
	jne	.L16
	movl	$16, %esi
	movl	$1, %edi
	call	calloc@PLT
	movq	%r12, (%rax)
	movq	$0, 8(%rax)
	movq	%rax, 8(%rbx)
	addq	$1, 16(%rbp)
	popq	%rbx
	.cfi_def_cfa_offset 24
	popq	%rbp
	.cfi_def_cfa_offset 16
	popq	%r12
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE45:
	.size	ioopm_linked_list_append, .-ioopm_linked_list_append
	.p2align 4
	.globl	ioopm_linked_list_prepend
	.type	ioopm_linked_list_prepend, @function
ioopm_linked_list_prepend:
.LFB46:
	.cfi_startproc
	endbr64
	pushq	%r13
	.cfi_def_cfa_offset 16
	.cfi_offset 13, -16
	pushq	%r12
	.cfi_def_cfa_offset 24
	.cfi_offset 12, -24
	pushq	%rbp
	.cfi_def_cfa_offset 32
	.cfi_offset 6, -32
	movq	%rsi, %rbp
	movl	$16, %esi
	pushq	%rbx
	.cfi_def_cfa_offset 40
	.cfi_offset 3, -40
	movq	%rdi, %rbx
	subq	$8, %rsp
	.cfi_def_cfa_offset 48
	movq	(%rdi), %r12
	movl	$1, %edi
	movq	8(%r12), %r13
	call	calloc@PLT
	movq	%rbp, (%rax)
	movq	%r13, 8(%rax)
	movq	%rax, 8(%r12)
	addq	$1, 16(%rbx)
	addq	$8, %rsp
	.cfi_def_cfa_offset 40
	popq	%rbx
	.cfi_def_cfa_offset 32
	popq	%rbp
	.cfi_def_cfa_offset 24
	popq	%r12
	.cfi_def_cfa_offset 16
	popq	%r13
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE46:
	.size	ioopm_linked_list_prepend, .-ioopm_linked_list_prepend
	.section	.text.unlikely,"ax",@progbits
.LCOLDB0:
	.text
.LHOTB0:
	.p2align 4
	.globl	ioopm_linked_list_insert
	.type	ioopm_linked_list_insert, @function
ioopm_linked_list_insert:
.LFB47:
	.cfi_startproc
	endbr64
	pushq	%r14
	.cfi_def_cfa_offset 16
	.cfi_offset 14, -16
	pushq	%r13
	.cfi_def_cfa_offset 24
	.cfi_offset 13, -24
	movq	%rdx, %r13
	pushq	%r12
	.cfi_def_cfa_offset 32
	.cfi_offset 12, -32
	pushq	%rbp
	.cfi_def_cfa_offset 40
	.cfi_offset 6, -40
	movq	%rdi, %rbp
	pushq	%rbx
	.cfi_def_cfa_offset 48
	.cfi_offset 3, -48
	testl	%esi, %esi
	jle	.L22
	movq	16(%rdi), %r12
	testq	%r12, %r12
	je	.L22
	movq	(%rdi), %rax
	subl	$1, %esi
	movq	%rax, %rbx
	jmp	.L25
	.p2align 4,,10
	.p2align 3
.L27:
	subl	$1, %esi
	jb	.L26
.L25:
	movq	8(%rbx), %rbx
	testq	%rbx, %rbx
	jne	.L27
.L29:
	movq	%rax, %rbx
	movq	8(%rax), %rax
	testq	%rax, %rax
	je	.L31
	movq	%rax, %rbx
	movq	8(%rax), %rax
	testq	%rax, %rax
	jne	.L29
	jmp	.L31
	.p2align 4,,10
	.p2align 3
.L22:
	movq	0(%rbp), %rbx
	movl	$16, %esi
	movl	$1, %edi
	movq	8(%rbx), %r12
	call	calloc@PLT
	movq	%r13, (%rax)
	movq	%r12, 8(%rax)
	movq	%rax, 8(%rbx)
	addq	$1, 16(%rbp)
	popq	%rbx
	.cfi_remember_state
	.cfi_def_cfa_offset 40
	popq	%rbp
	.cfi_def_cfa_offset 32
	popq	%r12
	.cfi_def_cfa_offset 24
	popq	%r13
	.cfi_def_cfa_offset 16
	popq	%r14
	.cfi_def_cfa_offset 8
	ret
	.p2align 4,,10
	.p2align 3
.L26:
	.cfi_restore_state
	movq	8(%rbx), %r14
	movl	$16, %esi
	movl	$1, %edi
	addq	$1, %r12
	call	calloc@PLT
	movq	%r13, (%rax)
	movq	%r14, 8(%rax)
	movq	%rax, 8(%rbx)
	movq	%r12, 16(%rbp)
	popq	%rbx
	.cfi_def_cfa_offset 40
	popq	%rbp
	.cfi_def_cfa_offset 32
	popq	%r12
	.cfi_def_cfa_offset 24
	popq	%r13
	.cfi_def_cfa_offset 16
	popq	%r14
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
	.section	.text.unlikely
	.cfi_startproc
	.type	ioopm_linked_list_insert.cold, @function
ioopm_linked_list_insert.cold:
.LFSB47:
.L31:
	.cfi_def_cfa_offset 48
	.cfi_offset 3, -48
	.cfi_offset 6, -40
	.cfi_offset 12, -32
	.cfi_offset 13, -24
	.cfi_offset 14, -16
	movl	$16, %esi
	movl	$1, %edi
	addq	$1, %r12
	call	calloc@PLT
	xorl	%edx, %edx
	movq	%r13, (%rax)
	movq	%rdx, 8(%rax)
	movq	%rax, 8(%rbx)
	movq	8, %rax
	movq	%r12, 16(%rbp)
	ud2
	.cfi_endproc
.LFE47:
	.text
	.size	ioopm_linked_list_insert, .-ioopm_linked_list_insert
	.section	.text.unlikely
	.size	ioopm_linked_list_insert.cold, .-ioopm_linked_list_insert.cold
.LCOLDE0:
	.text
.LHOTE0:
	.p2align 4
	.globl	ioopm_linked_list_remove
	.type	ioopm_linked_list_remove, @function
ioopm_linked_list_remove:
.LFB50:
	.cfi_startproc
	endbr64
	movq	16(%rdi), %rcx
	xorl	%eax, %eax
	testq	%rcx, %rcx
	je	.L43
	pushq	%r13
	.cfi_def_cfa_offset 16
	.cfi_offset 13, -16
	pushq	%r12
	.cfi_def_cfa_offset 24
	.cfi_offset 12, -24
	pushq	%rbp
	.cfi_def_cfa_offset 32
	.cfi_offset 6, -32
	pushq	%rbx
	.cfi_def_cfa_offset 40
	.cfi_offset 3, -40
	movq	%rdi, %rbx
	subq	$8, %rsp
	.cfi_def_cfa_offset 48
	testl	%esi, %esi
	jle	.L46
	movq	(%rdi), %rax
	subl	$1, %esi
	jmp	.L37
	.p2align 4,,10
	.p2align 3
.L39:
	subl	$1, %esi
	jb	.L38
.L37:
	movq	8(%rax), %rax
	testq	%rax, %rax
	jne	.L39
	addq	$8, %rsp
	.cfi_def_cfa_offset 40
	popq	%rbx
	.cfi_def_cfa_offset 32
	popq	%rbp
	.cfi_def_cfa_offset 24
	popq	%r12
	.cfi_def_cfa_offset 16
	popq	%r13
	.cfi_def_cfa_offset 8
	ret
	.p2align 4,,10
	.p2align 3
.L43:
	.cfi_restore 3
	.cfi_restore 6
	.cfi_restore 12
	.cfi_restore 13
	ret
	.p2align 4,,10
	.p2align 3
.L38:
	.cfi_def_cfa_offset 48
	.cfi_offset 3, -40
	.cfi_offset 6, -32
	.cfi_offset 12, -24
	.cfi_offset 13, -16
	movq	8(%rax), %rdi
	subq	$1, %rcx
	movq	%rcx, 16(%rbx)
	movq	(%rdx), %rbx
	movq	8(%rdi), %rdx
	movq	(%rdi), %rbp
	movq	%rdx, 8(%rax)
	call	free@PLT
	movq	%rbp, (%rbx)
.L36:
	addq	$8, %rsp
	.cfi_remember_state
	.cfi_def_cfa_offset 40
	movl	$1, %eax
	popq	%rbx
	.cfi_def_cfa_offset 32
	popq	%rbp
	.cfi_def_cfa_offset 24
	popq	%r12
	.cfi_def_cfa_offset 16
	popq	%r13
	.cfi_def_cfa_offset 8
	ret
	.p2align 4,,10
	.p2align 3
.L46:
	.cfi_restore_state
	movq	(%rdi), %rdi
	movq	(%rdx), %rbp
	movq	8(%rdi), %r13
	movq	(%rdi), %r12
	call	free@PLT
	movq	%r13, (%rbx)
	movq	%r12, 0(%rbp)
	subq	$1, 16(%rbx)
	jmp	.L36
	.cfi_endproc
.LFE50:
	.size	ioopm_linked_list_remove, .-ioopm_linked_list_remove
	.p2align 4
	.globl	ioopm_linked_list_get
	.type	ioopm_linked_list_get, @function
ioopm_linked_list_get:
.LFB51:
	.cfi_startproc
	endbr64
	cmpq	$0, 16(%rdi)
	movq	(%rdi), %rax
	je	.L54
	testl	%esi, %esi
	jns	.L49
	jmp	.L60
	.p2align 4,,10
	.p2align 3
.L52:
	subl	$1, %esi
	jb	.L51
.L49:
	movq	8(%rax), %rax
	testq	%rax, %rax
	jne	.L52
	ret
.L60:
	testq	%rax, %rax
	je	.L54
.L51:
	movq	(%rax), %rax
	movq	(%rdx), %rdx
	movq	%rax, (%rdx)
	movl	$1, %eax
	ret
	.p2align 4,,10
	.p2align 3
.L54:
	xorl	%eax, %eax
	ret
	.cfi_endproc
.LFE51:
	.size	ioopm_linked_list_get, .-ioopm_linked_list_get
	.p2align 4
	.globl	ioopm_linked_list_contains
	.type	ioopm_linked_list_contains, @function
ioopm_linked_list_contains:
.LFB52:
	.cfi_startproc
	endbr64
	pushq	%r12
	.cfi_def_cfa_offset 16
	.cfi_offset 12, -16
	pushq	%rbp
	.cfi_def_cfa_offset 24
	.cfi_offset 6, -24
	pushq	%rbx
	.cfi_def_cfa_offset 32
	.cfi_offset 3, -32
	movq	(%rdi), %rax
	movq	8(%rax), %rbx
	testq	%rbx, %rbx
	je	.L62
	movq	%rdi, %rbp
	movq	%rsi, %r12
	jmp	.L64
	.p2align 4,,10
	.p2align 3
.L71:
	movq	8(%rbx), %rbx
	testq	%rbx, %rbx
	je	.L62
.L64:
	movq	(%rbx), %rdi
	movq	%r12, %rsi
	call	*24(%rbp)
	testl	%eax, %eax
	jne	.L71
	popq	%rbx
	.cfi_remember_state
	.cfi_def_cfa_offset 24
	movl	$1, %eax
	popq	%rbp
	.cfi_def_cfa_offset 16
	popq	%r12
	.cfi_def_cfa_offset 8
	ret
	.p2align 4,,10
	.p2align 3
.L62:
	.cfi_restore_state
	popq	%rbx
	.cfi_def_cfa_offset 24
	xorl	%eax, %eax
	popq	%rbp
	.cfi_def_cfa_offset 16
	popq	%r12
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE52:
	.size	ioopm_linked_list_contains, .-ioopm_linked_list_contains
	.p2align 4
	.globl	ioopm_linked_list_size
	.type	ioopm_linked_list_size, @function
ioopm_linked_list_size:
.LFB53:
	.cfi_startproc
	endbr64
	movq	16(%rdi), %rax
	ret
	.cfi_endproc
.LFE53:
	.size	ioopm_linked_list_size, .-ioopm_linked_list_size
	.p2align 4
	.globl	ioopm_linked_list_is_empty
	.type	ioopm_linked_list_is_empty, @function
ioopm_linked_list_is_empty:
.LFB54:
	.cfi_startproc
	endbr64
	cmpq	$0, 16(%rdi)
	sete	%al
	ret
	.cfi_endproc
.LFE54:
	.size	ioopm_linked_list_is_empty, .-ioopm_linked_list_is_empty
	.p2align 4
	.globl	clear_links
	.type	clear_links, @function
clear_links:
.LFB55:
	.cfi_startproc
	endbr64
	testq	%rdi, %rdi
	je	.L82
	pushq	%rbx
	.cfi_def_cfa_offset 16
	.cfi_offset 3, -16
	movq	%rdi, %rbx
	.p2align 4,,10
	.p2align 3
.L75:
	movq	%rbx, %rdi
	movq	8(%rbx), %rbx
	call	free@PLT
	testq	%rbx, %rbx
	jne	.L75
	popq	%rbx
	.cfi_def_cfa_offset 8
	ret
	.p2align 4,,10
	.p2align 3
.L82:
	.cfi_restore 3
	ret
	.cfi_endproc
.LFE55:
	.size	clear_links, .-clear_links
	.p2align 4
	.globl	ioopm_linked_list_clear
	.type	ioopm_linked_list_clear, @function
ioopm_linked_list_clear:
.LFB56:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	pushq	%rbx
	.cfi_def_cfa_offset 24
	.cfi_offset 3, -24
	subq	$8, %rsp
	.cfi_def_cfa_offset 32
	movq	(%rdi), %rax
	movq	8(%rax), %rbx
	testq	%rbx, %rbx
	je	.L85
	movq	%rdi, %rbp
	.p2align 4,,10
	.p2align 3
.L87:
	movq	%rbx, %rdi
	movq	8(%rbx), %rbx
	call	free@PLT
	testq	%rbx, %rbx
	jne	.L87
	movq	0(%rbp), %rax
	movq	$0, 8(%rax)
	movq	$0, 16(%rbp)
.L85:
	addq	$8, %rsp
	.cfi_def_cfa_offset 24
	popq	%rbx
	.cfi_def_cfa_offset 16
	popq	%rbp
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE56:
	.size	ioopm_linked_list_clear, .-ioopm_linked_list_clear
	.p2align 4
	.globl	ioopm_linked_list_all
	.type	ioopm_linked_list_all, @function
ioopm_linked_list_all:
.LFB57:
	.cfi_startproc
	endbr64
	pushq	%r13
	.cfi_def_cfa_offset 16
	.cfi_offset 13, -16
	pushq	%r12
	.cfi_def_cfa_offset 24
	.cfi_offset 12, -24
	pushq	%rbp
	.cfi_def_cfa_offset 32
	.cfi_offset 6, -32
	pushq	%rbx
	.cfi_def_cfa_offset 40
	.cfi_offset 3, -40
	subq	$8, %rsp
	.cfi_def_cfa_offset 48
	movq	(%rdi), %rax
	movq	8(%rax), %rbx
	testq	%rbx, %rbx
	je	.L94
	movq	%rdi, %rbp
	movq	%rsi, %r13
	movq	%rdx, %r12
	jmp	.L96
	.p2align 4,,10
	.p2align 3
.L105:
	movq	8(%rbx), %rbx
	testq	%rbx, %rbx
	je	.L94
.L96:
	xorl	%edi, %edi
	movq	(%rbx), %rsi
	movq	%rbp, %rcx
	movq	%r12, %rdx
	call	*%r13
	testb	%al, %al
	jne	.L105
	addq	$8, %rsp
	.cfi_remember_state
	.cfi_def_cfa_offset 40
	popq	%rbx
	.cfi_def_cfa_offset 32
	popq	%rbp
	.cfi_def_cfa_offset 24
	popq	%r12
	.cfi_def_cfa_offset 16
	popq	%r13
	.cfi_def_cfa_offset 8
	ret
	.p2align 4,,10
	.p2align 3
.L94:
	.cfi_restore_state
	addq	$8, %rsp
	.cfi_def_cfa_offset 40
	movl	$1, %eax
	popq	%rbx
	.cfi_def_cfa_offset 32
	popq	%rbp
	.cfi_def_cfa_offset 24
	popq	%r12
	.cfi_def_cfa_offset 16
	popq	%r13
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE57:
	.size	ioopm_linked_list_all, .-ioopm_linked_list_all
	.p2align 4
	.globl	ioopm_linked_list_any
	.type	ioopm_linked_list_any, @function
ioopm_linked_list_any:
.LFB58:
	.cfi_startproc
	endbr64
	pushq	%r13
	.cfi_def_cfa_offset 16
	.cfi_offset 13, -16
	pushq	%r12
	.cfi_def_cfa_offset 24
	.cfi_offset 12, -24
	pushq	%rbp
	.cfi_def_cfa_offset 32
	.cfi_offset 6, -32
	pushq	%rbx
	.cfi_def_cfa_offset 40
	.cfi_offset 3, -40
	subq	$8, %rsp
	.cfi_def_cfa_offset 48
	movq	(%rdi), %rax
	movq	8(%rax), %rbx
	testq	%rbx, %rbx
	je	.L107
	movq	%rdi, %rbp
	movq	%rsi, %r13
	movq	%rdx, %r12
	jmp	.L109
	.p2align 4,,10
	.p2align 3
.L115:
	movq	8(%rbx), %rbx
	testq	%rbx, %rbx
	je	.L107
.L109:
	xorl	%edi, %edi
	movq	(%rbx), %rsi
	movq	%rbp, %rcx
	movq	%r12, %rdx
	call	*%r13
	testb	%al, %al
	je	.L115
	addq	$8, %rsp
	.cfi_remember_state
	.cfi_def_cfa_offset 40
	popq	%rbx
	.cfi_def_cfa_offset 32
	popq	%rbp
	.cfi_def_cfa_offset 24
	popq	%r12
	.cfi_def_cfa_offset 16
	popq	%r13
	.cfi_def_cfa_offset 8
	ret
	.p2align 4,,10
	.p2align 3
.L107:
	.cfi_restore_state
	addq	$8, %rsp
	.cfi_def_cfa_offset 40
	xorl	%eax, %eax
	popq	%rbx
	.cfi_def_cfa_offset 32
	popq	%rbp
	.cfi_def_cfa_offset 24
	popq	%r12
	.cfi_def_cfa_offset 16
	popq	%r13
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE58:
	.size	ioopm_linked_list_any, .-ioopm_linked_list_any
	.p2align 4
	.globl	ioopm_linked_list_apply_to_all
	.type	ioopm_linked_list_apply_to_all, @function
ioopm_linked_list_apply_to_all:
.LFB59:
	.cfi_startproc
	endbr64
	pushq	%r12
	.cfi_def_cfa_offset 16
	.cfi_offset 12, -16
	pushq	%rbp
	.cfi_def_cfa_offset 24
	.cfi_offset 6, -24
	pushq	%rbx
	.cfi_def_cfa_offset 32
	.cfi_offset 3, -32
	movq	(%rdi), %rax
	movq	8(%rax), %rbx
	testq	%rbx, %rbx
	je	.L116
	movq	%rsi, %r12
	movq	%rdx, %rbp
	.p2align 4,,10
	.p2align 3
.L118:
	movq	%rbx, %rsi
	movq	%rbp, %rdx
	xorl	%edi, %edi
	call	*%r12
	movq	8(%rbx), %rbx
	testq	%rbx, %rbx
	jne	.L118
.L116:
	popq	%rbx
	.cfi_def_cfa_offset 24
	popq	%rbp
	.cfi_def_cfa_offset 16
	popq	%r12
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE59:
	.size	ioopm_linked_list_apply_to_all, .-ioopm_linked_list_apply_to_all
	.ident	"GCC: (Ubuntu 13.3.0-6ubuntu2~24.04) 13.3.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	1f - 0f
	.long	4f - 1f
	.long	5
0:
	.string	"GNU"
1:
	.align 8
	.long	0xc0000002
	.long	3f - 2f
2:
	.long	0x3
3:
	.align 8
4:
