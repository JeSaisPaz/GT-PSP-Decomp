/* GT PSP EBOOT 0x0037734c - longjmp: resume at the matching setjmp (0x003772e4) with a nonzero value */
#include "gen_bulk2_33_i.h"
#if defined(__x86_64__) && !defined(_WIN32)
__attribute__((naked)) s32 gen_33_i_0037734c(__attribute__((unused)) u32 value, __attribute__((unused)) s32 value2)
{
    __asm__(
        "movl %edi, %edi\n\t"
        "movl %esi, %eax\n\t"
        "testl %eax, %eax\n\t"
        "jne 1f\n\t"
        "incl %eax\n"
        "1:\n\t"
        "movq 0(%rdi), %rbx\n\t"
        "movq 8(%rdi), %rbp\n\t"
        "movq 16(%rdi), %r12\n\t"
        "movq 24(%rdi), %r13\n\t"
        "movq 32(%rdi), %r14\n\t"
        "movq 40(%rdi), %r15\n\t"
        "movq 48(%rdi), %rsp\n\t"
        "jmpq *56(%rdi)");
}
#else
s32 gen_33_i_0037734c(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    value2 = 1;
  }
  return value2;
}
#endif
