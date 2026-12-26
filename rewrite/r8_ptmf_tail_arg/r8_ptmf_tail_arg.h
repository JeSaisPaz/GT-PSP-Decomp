#ifndef R8_PTMF_TAIL_ARG_H
#define R8_PTMF_TAIL_ARG_H

#include "../include/gt_types.h"

typedef struct R8PtaObject { GT_PTR32(const u8) vtable; } __attribute__((packed)) R8PtaObject;
typedef struct R8PtaSelf {
    u8 pad0[0x14];
    u32 first_function;
    u32 first_adjust;
    u8 pad1c[8];
    u32 second_function;
    u32 second_adjust;
} R8PtaSelf;
_Static_assert(sizeof(R8PtaSelf) == 0x2c, "R8PtaSelf size");
typedef R8PtaObject *(*R8PtaCalleeFn)(R8PtaObject *receiver, R8PtaObject *object, u32 function, u32 call_arg);
typedef void (*R8PtaTailFn)(R8PtaObject *receiver, u32 extra);
typedef struct R8PtaFirstSlot { GT_FNPTR32(R8PtaCalleeFn) fn; } __attribute__((packed)) R8PtaFirstSlot;
typedef struct R8PtaSecondSlot { GT_FNPTR32(R8PtaTailFn) fn; } __attribute__((packed)) R8PtaSecondSlot;
static inline R8PtaObject *r8_pta_adjust(R8PtaObject *object, u32 adjust)
{
    return (R8PtaObject *)((u8 *)object + (u32)((s32)adjust >> 1));
}
static inline R8PtaCalleeFn r8_pta_callee(R8PtaObject *object, u32 function, u32 adjust)
{
    if ((adjust & 1u) != 0u)
        return GT_LOAD_FN(R8PtaCalleeFn, ((const R8PtaFirstSlot *)((const u8 *)GT_LOAD_P(const u8, object->vtable) + function))->fn);
    { union { u32 word; GT_FNPTR32(R8PtaCalleeFn) fn; } u; u.word = function; return GT_LOAD_FN(R8PtaCalleeFn, u.fn); }
}
static inline R8PtaTailFn r8_pta_tail(R8PtaObject *object, u32 function, u32 adjust)
{
    if ((adjust & 1u) != 0u)
        return GT_LOAD_FN(R8PtaTailFn, ((const R8PtaSecondSlot *)((const u8 *)GT_LOAD_P(const u8, object->vtable) + function))->fn);
    { union { u32 word; GT_FNPTR32(R8PtaTailFn) fn; } u; u.word = function; return GT_LOAD_FN(R8PtaTailFn, u.fn); }
}

void r8_ptmf_tail_arg_003e7a90(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003e7d58(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003e8040(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003ebd54(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003eef18(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003ef4c0(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003efb14(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003f1b70(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003f3b00(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003f46e8(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003f8460(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003f9460(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003fa724(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_003ffa90(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_00400648(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_0040206c(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_00404bd4(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_00404ed4(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_004057cc(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_0040af94(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_0040b638(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_0040e0e8(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_0040f2e8(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_0041172c(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_00411a84(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_00425b8c(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_00428928(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);
void r8_ptmf_tail_arg_00432bd4(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg);

#endif
