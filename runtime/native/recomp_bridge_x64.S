/* System V x86-64 ends of the native <-> recompiled bridge (recomp_bridge.cpp); game code has that convention on
 * Windows too (gt_guest_abi.h). */
    .text

/* A patched native function entry jumps here with r11d = its guest address and the caller's SysV
 * arguments untouched. GtRecompCall (recomp_bridge.cpp): gpr[6], xmm[8], rax, xmm0, stack. */
    .globl gt_recomp_entry
    .balign 16
gt_recomp_entry:
    .cfi_startproc
    push %rbp
    .cfi_def_cfa_offset 16
    .cfi_offset %rbp, -16
    mov %rsp, %rbp
    .cfi_def_cfa_register %rbp
    sub $144, %rsp
    mov %rdi, 0(%rsp)
    mov %rsi, 8(%rsp)
    mov %rdx, 16(%rsp)
    mov %rcx, 24(%rsp)
    mov %r8, 32(%rsp)
    mov %r9, 40(%rsp)
    movsd %xmm0, 48(%rsp)
    movsd %xmm1, 56(%rsp)
    movsd %xmm2, 64(%rsp)
    movsd %xmm3, 72(%rsp)
    movsd %xmm4, 80(%rsp)
    movsd %xmm5, 88(%rsp)
    movsd %xmm6, 96(%rsp)
    movsd %xmm7, 104(%rsp)
    lea 16(%rbp), %rax
    mov %rax, 128(%rsp)
    mov %r11d, %edi
    mov %rsp, %rsi
    call gt_recomp_call
    mov 112(%rsp), %rax
    movsd 120(%rsp), %xmm0
    leave
    .cfi_def_cfa %rsp, 8
    ret
    .cfi_endproc

/* void gt_native_invoke(const void *fn, GtNativeInvoke *call): gpr[6], xmm[8], rax, xmm0, stack, nstack. */
    .globl gt_native_invoke
    .balign 16
gt_native_invoke:
    .cfi_startproc
    push %rbp
    .cfi_def_cfa_offset 16
    .cfi_offset %rbp, -16
    mov %rsp, %rbp
    .cfi_def_cfa_register %rbp
    push %rbx
    .cfi_offset %rbx, -24
    push %r12
    .cfi_offset %r12, -32
    mov %rdi, %r11
    mov %rsi, %rbx
    mov 136(%rbx), %rcx
    lea 1(%rcx), %rax
    and $-2, %rax
    shl $3, %rax
    sub %rax, %rsp
    mov 128(%rbx), %rsi
    mov %rsp, %rdi
    rep movsq
    movsd 48(%rbx), %xmm0
    movsd 56(%rbx), %xmm1
    movsd 64(%rbx), %xmm2
    movsd 72(%rbx), %xmm3
    movsd 80(%rbx), %xmm4
    movsd 88(%rbx), %xmm5
    movsd 96(%rbx), %xmm6
    movsd 104(%rbx), %xmm7
    mov 0(%rbx), %rdi
    mov 8(%rbx), %rsi
    mov 16(%rbx), %rdx
    mov 24(%rbx), %rcx
    mov 32(%rbx), %r8
    mov 40(%rbx), %r9
    call *%r11
    mov %rax, 112(%rbx)
    movsd %xmm0, 120(%rbx)
    lea -16(%rbp), %rsp
    pop %r12
    pop %rbx
    pop %rbp
    .cfi_def_cfa %rsp, 8
    ret
    .cfi_endproc

#ifdef __ELF__
    .section .note.GNU-stack,"",@progbits
#endif
