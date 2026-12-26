#ifndef R8_PTMF_TAIL_H
#define R8_PTMF_TAIL_H

#include "../include/gt_types.h"

typedef struct R8PttObject { GT_PTR32(const u8) vtable; } __attribute__((packed)) R8PttObject;
typedef struct R8PttObjectBox { GT_PTR32(R8PttObject) object; } R8PttObjectBox;
typedef struct R8PttSelf {
    u8 pad0[0x14];
    u32 first_function;
    u32 first_adjust;
    u32 second_function;
    u32 second_adjust;
} R8PttSelf;
_Static_assert(sizeof(R8PttSelf) == 0x24, "R8PttSelf size");
typedef R8PttObject *(*R8PttCalleeFn)(R8PttObject *receiver, u32 adjust, R8PttObject *object, u32 function, u32 callee);
typedef void (*R8PttTailFn)(R8PttObject *receiver, R8PttObject *result);
typedef struct R8PttFirstSlot { GT_FNPTR32(R8PttCalleeFn) fn; } __attribute__((packed)) R8PttFirstSlot;
typedef struct R8PttSecondSlot { GT_FNPTR32(R8PttTailFn) fn; } __attribute__((packed)) R8PttSecondSlot;

void r8_ptmf_tail_003f7cb8(R8PttSelf *self, u32 ignored, const R8PttObjectBox *slot);
void r8_ptmf_tail_00404078(R8PttSelf *self, u32 ignored, const R8PttObjectBox *slot);
void r8_ptmf_tail_00406058(R8PttSelf *self, u32 ignored, const R8PttObjectBox *slot);
void r8_ptmf_tail_004108d0(R8PttSelf *self, u32 ignored, const R8PttObjectBox *slot);

#endif
