/* GT PSP EBOOT 0x003772e4 - setjmp: save the callee-saved registers, return 0; longjmp
 * (0x0037734c) returns here a second time with its value */
#include "p2r9_misc.h"
#if defined(__x86_64__) && !defined(_WIN32)
/* shortcut: System V register set only; Win64 also needs rdi, rsi and xmm6-15, which exceed the 0x5c-byte block */
__attribute__((naked)) u32 p2r9_misc_003772e4(__attribute__((unused)) GtMiscCalleeContext *context)
{
    __asm__(
        "movq %rbx, 0(%rdi)\n\t"
        "movq %rbp, 8(%rdi)\n\t"
        "movq %r12, 16(%rdi)\n\t"
        "movq %r13, 24(%rdi)\n\t"
        "movq %r14, 32(%rdi)\n\t"
        "movq %r15, 40(%rdi)\n\t"
        "leaq 8(%rsp), %rax\n\t"
        "movq %rax, 48(%rdi)\n\t"
        "movq (%rsp), %rax\n\t"
        "movq %rax, 56(%rdi)\n\t"
        "xorl %eax, %eax\n\t"
        "ret");
}
#else

u32 p2r9_misc_003772e4(GtMiscCalleeContext *context)
{
#if defined(__mips__)
    register GtMiscCalleeContext *base __asm__("$4") = context;
    __asm__ volatile(
        "sw $s0, 0(%0)\n\t"
        "sw $s1, 4(%0)\n\t"
        "sw $s2, 8(%0)\n\t"
        "sw $s3, 12(%0)\n\t"
        "sw $s4, 16(%0)\n\t"
        "sw $s5, 20(%0)\n\t"
        "sw $s6, 24(%0)\n\t"
        "sw $s7, 28(%0)\n\t"
        "sw $sp, 32(%0)\n\t"
        "sw $fp, 36(%0)\n\t"
        "sw $ra, 40(%0)\n\t"
        "swc1 $f20, 44(%0)\n\t"
        "swc1 $f21, 48(%0)\n\t"
        "swc1 $f22, 52(%0)\n\t"
        "swc1 $f23, 56(%0)\n\t"
        "swc1 $f24, 60(%0)\n\t"
        "swc1 $f25, 64(%0)\n\t"
        "swc1 $f26, 68(%0)\n\t"
        "swc1 $f27, 72(%0)\n\t"
        "swc1 $f28, 76(%0)\n\t"
        "swc1 $f29, 80(%0)\n\t"
        "swc1 $f30, 84(%0)\n\t"
        "swc1 $f31, 88(%0)\n\t"
        : : "r"(base) : "memory");
    return 0u;
#else
#error "setjmp: no context layout for this host"
#endif
}
#endif
