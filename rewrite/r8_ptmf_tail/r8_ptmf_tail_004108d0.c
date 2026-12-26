/* GT PSP EBOOT 0x004108d0 - r8_ptmf_tail_004108d0 */
#include "r8_ptmf_tail.h"

void r8_ptmf_tail_004108d0(R8PttSelf *self, u32 ignored, const R8PttObjectBox *slot)
{
    R8PttObject *object = GT_LOAD_P(R8PttObject, slot->object);
    u32 adjust = self->first_adjust;
    u32 function = self->first_function;
    R8PttObject *receiver = (R8PttObject *)((u8 *)object + (u32)((s32)adjust >> 1));
    R8PttCalleeFn callee;
    R8PttObject *result;
    u32 second_adjust, second_function;
    R8PttObject *receiver_next;
    R8PttTailFn target;
    (void)ignored;
    if ((adjust & 1u) != 0u) {
        const R8PttFirstSlot *s = (const R8PttFirstSlot *)((const u8 *)GT_LOAD_P(const u8, receiver->vtable) + function);
        callee = GT_LOAD_FN(R8PttCalleeFn, s->fn);
    } else {
        union { u32 word; GT_FNPTR32(R8PttCalleeFn) fn; } u;
        u.word = function;
        callee = GT_LOAD_FN(R8PttCalleeFn, u.fn);
    }
    {
        union { GT_FNPTR32(R8PttCalleeFn) fn; u32 word; } cw;
        GT_STORE_P(cw.fn , callee);
        result = callee(receiver, adjust, object, function, cw.word);
    }
    /* callee is the same word the original passes in t0: for plain pointers it is function */
    second_adjust = self->second_adjust;
    second_function = self->second_function;
    receiver_next = (R8PttObject *)((u8 *)result + (u32)((s32)second_adjust >> 1));
    if ((second_adjust & 1u) != 0u) {
        const R8PttSecondSlot *s = (const R8PttSecondSlot *)((const u8 *)GT_LOAD_P(const u8, receiver_next->vtable) + second_function);
        target = GT_LOAD_FN(R8PttTailFn, s->fn);
    } else {
        union { u32 word; GT_FNPTR32(R8PttTailFn) fn; } u;
        u.word = second_function;
        target = GT_LOAD_FN(R8PttTailFn, u.fn);
    }
    target(receiver_next, result);
}
