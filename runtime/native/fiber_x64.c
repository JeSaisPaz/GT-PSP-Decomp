/* x86-64 context switch behind gt_fiber (Linux and Windows). A switch saves the callee-saved registers and the
 * FP control words on the fiber's own stack; no system call (swapcontext makes one per switch for the signal
 * mask, and the host switches twice per HLE import). Windows also gets the stack bounds of the thread block
 * switched, which stack probes and exception dispatch check, and cannot use its own fibers: CreateFiberEx takes
 * no stack address, while pointers to guest-thread locals must be guest addresses. */
#include "gt_fiber.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct gt_fiber {
    void *sp;
    gt_fiber_fn fn;
    void *arg;
};

static _Thread_local gt_fiber g_main_fiber;
static _Thread_local gt_fiber *g_current;

/* Pushes the state, stores rsp in *save, continues on `to` (a stack this function or gt_fiber_create left). */
void gt_fiber_swap(void **save, void *to);
#ifdef _WIN32
__asm__(".text\n"
        ".globl gt_fiber_swap\n"
        "gt_fiber_swap:\n"
        "    push %rbp\n"
        "    push %rbx\n"
        "    push %r12\n"
        "    push %r13\n"
        "    push %r14\n"
        "    push %r15\n"
        "    push %rdi\n"
        "    push %rsi\n"
        "    sub $168, %rsp\n"
        "    movups %xmm6, 8(%rsp)\n"
        "    movups %xmm7, 24(%rsp)\n"
        "    movups %xmm8, 40(%rsp)\n"
        "    movups %xmm9, 56(%rsp)\n"
        "    movups %xmm10, 72(%rsp)\n"
        "    movups %xmm11, 88(%rsp)\n"
        "    movups %xmm12, 104(%rsp)\n"
        "    movups %xmm13, 120(%rsp)\n"
        "    movups %xmm14, 136(%rsp)\n"
        "    movups %xmm15, 152(%rsp)\n"
        "    stmxcsr (%rsp)\n"
        "    fnstcw 4(%rsp)\n"
        "    mov %gs:0x30, %rax\n"
        "    push 0x08(%rax)\n"   /* StackBase (top) */
        "    push 0x10(%rax)\n"   /* StackLimit (bottom) */
        "    push 0x1478(%rax)\n" /* DeallocationStack */
        "    mov %rsp, (%rcx)\n"
        "    mov %rdx, %rsp\n"
        "    pop 0x1478(%rax)\n"
        "    pop 0x10(%rax)\n"
        "    pop 0x08(%rax)\n"
        "    ldmxcsr (%rsp)\n"
        "    fldcw 4(%rsp)\n"
        "    movups 8(%rsp), %xmm6\n"
        "    movups 24(%rsp), %xmm7\n"
        "    movups 40(%rsp), %xmm8\n"
        "    movups 56(%rsp), %xmm9\n"
        "    movups 72(%rsp), %xmm10\n"
        "    movups 88(%rsp), %xmm11\n"
        "    movups 104(%rsp), %xmm12\n"
        "    movups 120(%rsp), %xmm13\n"
        "    movups 136(%rsp), %xmm14\n"
        "    movups 152(%rsp), %xmm15\n"
        "    add $168, %rsp\n"
        "    pop %rsi\n"
        "    pop %rdi\n"
        "    pop %r15\n"
        "    pop %r14\n"
        "    pop %r13\n"
        "    pop %r12\n"
        "    pop %rbx\n"
        "    pop %rbp\n"
        "    ret\n");
#else
__asm__(".text\n"
        ".globl gt_fiber_swap\n"
        ".type gt_fiber_swap, @function\n"
        "gt_fiber_swap:\n"
        "    push %rbp\n"
        "    push %rbx\n"
        "    push %r12\n"
        "    push %r13\n"
        "    push %r14\n"
        "    push %r15\n"
        "    sub $8, %rsp\n"
        "    stmxcsr (%rsp)\n"
        "    fnstcw 4(%rsp)\n"
        "    mov %rsp, (%rdi)\n"
        "    mov %rsi, %rsp\n"
        "    ldmxcsr (%rsp)\n"
        "    fldcw 4(%rsp)\n"
        "    add $8, %rsp\n"
        "    pop %r15\n"
        "    pop %r14\n"
        "    pop %r13\n"
        "    pop %r12\n"
        "    pop %rbx\n"
        "    pop %rbp\n"
        "    ret\n"
        ".size gt_fiber_swap, .-gt_fiber_swap\n");
#endif

gt_fiber *gt_fiber_main(void)
{
    if (g_current == NULL)
        g_current = &g_main_fiber;
    return &g_main_fiber;
}

gt_fiber *gt_fiber_current(void)
{
    return g_current != NULL ? g_current : gt_fiber_main();
}

static void fiber_entry(void)
{
    gt_fiber *f = g_current;
    f->fn(f->arg);
    fputs("gt_fiber: fiber function returned\n", stderr);
    abort();
}

gt_fiber *gt_fiber_create(void *stack, size_t size, gt_fiber_fn fn, void *arg)
{
    if (stack == NULL || fn == NULL || ((uintptr_t)stack & 15u) != 0u || (size & 15u) != 0u || size < 4096u)
        return NULL;
    gt_fiber *f = (gt_fiber *)calloc(1, sizeof *f);
    if (f == NULL)
        return NULL;
    /* As gt_fiber_swap leaves a stack: FP control words, registers, return address. The return into
     * fiber_entry leaves rsp 8 below a 16-byte boundary, as a call would; the word there is a null
     * return address that ends backtraces. */
#ifdef _WIN32
    enum { REGISTERS = 8 + 20, SHADOW = 4 }; /* with xmm6-15; the caller's 32 bytes for a Windows callee */
#else
    enum { REGISTERS = 6, SHADOW = 0 };
#endif
    uint64_t *top = (uint64_t *)((char *)stack + size) - 1 - SHADOW;
    top[0] = 0u;
    top[-1] = (uint64_t)(uintptr_t)&fiber_entry;
    for (int i = 2; i < 2 + REGISTERS; ++i)
        top[-i] = 0u;
    uint32_t *fp = (uint32_t *)&top[-2 - REGISTERS];
    __asm__ volatile("stmxcsr %0\n\tfnstcw %1" : "=m"(fp[0]), "=m"(fp[1]));
#ifdef _WIN32
    uint64_t *bounds = (uint64_t *)fp;
    *--bounds = (uint64_t)(uintptr_t)stack + size;
    *--bounds = (uint64_t)(uintptr_t)stack;
    *--bounds = (uint64_t)(uintptr_t)stack;
    f->sp = bounds;
#else
    f->sp = fp;
#endif
    f->fn = fn;
    f->arg = arg;
    return f;
}

void gt_fiber_switch(gt_fiber *to)
{
    gt_fiber *from = gt_fiber_current();
    if (to == from)
        return;
    g_current = to;
    gt_fiber_swap(&from->sp, to->sp);
}

void gt_fiber_destroy(gt_fiber *fiber)
{
    if (fiber != NULL && fiber != &g_main_fiber && fiber != g_current)
        free(fiber);
}
