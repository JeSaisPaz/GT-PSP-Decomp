/* Fixed-width types shared by every readable rewrite (both build targets). */
#ifndef GT_TYPES_H
#define GT_TYPES_H

#include <stddef.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;

/* Layout asserts on structs that contain pointers hold only on the 32-bit PSP target; guard them with
 * `#if GT_GUEST_LAYOUT`. Pointer-free structs keep unguarded asserts (same layout on both targets). */
#if UINTPTR_MAX == 0xffffffffu
#define GT_GUEST_LAYOUT 1
#else
#define GT_GUEST_LAYOUT 0
#endif

/* Byte distance of p past the previous `align` boundary (align = 2, 4, 8, 16, 32 or 64): the only
 * sanctioned pointer->integer step outside this directory, for alignment tests such as `p & 0xf`.
 * The mask is clamped to 6 bits so it can never expose an address. On the native build it acts on
 * real host pointers; native allocators must give at least the PSP's alignment (Decisions § Native 64-bit). */
static inline u32 gt_ptr_misalign(const void *p, u32 align)
{
    return (u32)((uintptr_t)p & ((align - 1u) & 63u));
}

/* Guest-layout pointer storage (Decisions § Native x64: low-4GB model). Struct members that hold
 * pointers are declared GT_PTR32(T) / GT_FNPTR32(FnT) and accessed through GT_LOAD_* / GT_STORE_P:
 * on psp-gcc they are plain pointers (identity, byte-identical output); on x64 they are 4-byte words
 * holding addresses below 4 GiB, so every struct keeps the guest layout. Locals, parameters and return
 * values stay native pointers. These two helpers are the only sanctioned u32<->pointer steps. */
static inline void *gt_ptr_from_u32(u32 v)
{
    return (void *)(uintptr_t)v;
}

static inline u32 gt_u32_from_ptr(const void *p)
{
#ifdef GT_DEBUG
    if ((uintptr_t)p > 0xffffffffu)
        __builtin_trap(); /* a host pointer escaped the low-4GB arena */
#endif
    return (u32)(uintptr_t)p;
}

#if GT_GUEST_LAYOUT
#define GT_PTR32(T) T *
#define GT_FNPTR32(FnT) FnT
/* Cast like the native branch, so the guest build (r9) runs the code native ships. */
#define GT_LOAD_P(T, f) ((T *)(f))
#define GT_LOAD_FN(FnT, f) ((FnT)(f))
#define GT_STORE_P(f, p) ((f) = (p))
#define GT_SLOT_INIT
#define GT_FRAME_INIT
#else
#define GT_PTR32(T) u32
#define GT_FNPTR32(FnT) u32
#define GT_LOAD_P(T, f) ((T *)gt_ptr_from_u32(f))
#define GT_LOAD_FN(FnT, f) ((FnT)gt_ptr_from_u32(f))
#define GT_STORE_P(f, p) ((f) = gt_u32_from_ptr(p))
/* a native pointer local that a callee fills through a 32-bit slot: the upper half stays zero */
#define GT_SLOT_INIT = 0
/* a stack frame the original reads before writing it; psp-gcc would call memset, which r9 sees as an extra call */
#define GT_FRAME_INIT = {0}
#endif

/* GT_POLL(): at the back-edge of a loop that waits for state an interrupt, alarm or another thread
 * changes (a vblank flag, a sound/SGX status word). On the PSP its own interrupts end such loops, so
 * psp-gcc gets nothing; natively guest time advances only at imports, so gt_native_poll()
 * (runtime/native) runs the recompiled build's loop-edge rule there. */
#if GT_GUEST_LAYOUT
#define GT_POLL() ((void)0)
#else
void gt_native_poll(void);
#define GT_POLL() gt_native_poll()
#endif

/* GT_STACK_KEY(local): an address in the running thread's guest stack, for the EBOOT's lookup of the current
 * thread by its stack pointer (0x32a13c). Natively locals live on the host fiber's stack, so the kernel
 * context at the top of the guest stack stands for them. */
/* gt_k0(): $k0, the running thread's kernel context (guest memory, guest layout; word 1 is the PSP
 * libc reent pointer). Ghidra does not model $k0. psp-gcc uses the register itself, as the original's
 * `lw v0,4(k0)` / `sw s5,4(k0)`; natively gt_native_k0() (runtime/native) returns the kernel context
 * of the HLE's current thread. */
#if GT_GUEST_LAYOUT
static inline u32 *gt_k0(void)
{
    register u32 *k0 __asm__("$26");
    return k0;
}
#define GT_STACK_KEY(local) gt_u32_from_ptr(local)
#else
u32 *gt_native_k0(void);
#define gt_k0() gt_native_k0()
#define GT_STACK_KEY(local) ((void) (local), gt_u32_from_ptr(gt_native_k0()))
#endif

/* gt_stack_address(local): an address on the running thread's stack, for the libc's thread table, which
 * finds a thread by the guest stack range its stack pointer lies in (0x32a13c). Native locals live on a
 * host fiber stack, so natively gt_native_sp() (runtime/native) returns the thread's guest stack pointer. */
#if GT_GUEST_LAYOUT
#define gt_stack_address(local) gt_u32_from_ptr(local)
#else
u32 gt_native_sp(void);
#define gt_stack_address(local) ((void)(local), gt_native_sp())
#endif

#endif
