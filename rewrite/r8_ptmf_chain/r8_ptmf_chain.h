#ifndef R8_PTMF_CHAIN_H
#define R8_PTMF_CHAIN_H

#include "../include/gt_types.h"

typedef struct R8PtcObject { GT_PTR32(const u8) vtable; } __attribute__((packed)) R8PtcObject;
typedef struct R8PtcSelf {
    u8 pad0[0x14];
    u32 first_function;
    u32 first_adjust;
    u8 pad1c[8];
    u32 second_function;
    u32 second_adjust;
} R8PtcSelf;
_Static_assert(sizeof(R8PtcSelf) == 0x2c, "R8PtcSelf size");
typedef R8PtcObject *(*R8PtcCalleeFn)(R8PtcObject *receiver, R8PtcObject *object, u32 function, u32 call_arg);
typedef void (*R8PtcTailFn)(R8PtcObject *receiver, u32 flag);
typedef struct R8PtcFirstSlot { GT_FNPTR32(R8PtcCalleeFn) fn; } __attribute__((packed)) R8PtcFirstSlot;
typedef struct R8PtcSecondSlot { GT_FNPTR32(R8PtcTailFn) fn; } __attribute__((packed)) R8PtcSecondSlot;
static inline R8PtcObject *r8_ptc_adjust(R8PtcObject *object, u32 adjust)
{
    return (R8PtcObject *)((u8 *)object + (u32)((s32)adjust >> 1));
}
static inline R8PtcCalleeFn r8_ptc_callee(R8PtcObject *object, u32 function, u32 adjust)
{
    if ((adjust & 1u) != 0u)
        return GT_LOAD_FN(R8PtcCalleeFn, ((const R8PtcFirstSlot *)((const u8 *)GT_LOAD_P(const u8, object->vtable) + function))->fn);
    { union { u32 word; GT_FNPTR32(R8PtcCalleeFn) fn; } u; u.word = function; return GT_LOAD_FN(R8PtcCalleeFn, u.fn); }
}
static inline R8PtcTailFn r8_ptc_tail(R8PtcObject *object, u32 function, u32 adjust)
{
    if ((adjust & 1u) != 0u)
        return GT_LOAD_FN(R8PtcTailFn, ((const R8PtcSecondSlot *)((const u8 *)GT_LOAD_P(const u8, object->vtable) + function))->fn);
    { union { u32 word; GT_FNPTR32(R8PtcTailFn) fn; } u; u.word = function; return GT_LOAD_FN(R8PtcTailFn, u.fn); }
}

void r8_ptmf_chain_003e747c(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_003ea1e4(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_003eebc0(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_003f00f0(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_003f27ac(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_003f802c(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_003f9bd4(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_003fb4e0(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_003fc4ac(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_003fffe4(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_00401d14(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_00403ab8(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_004065a8(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_00407d68(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_00411454(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_00419100(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);
void r8_ptmf_chain_0041a4fc(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg);

#endif
