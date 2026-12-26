/* GT PSP EBOOT 0x004197f8 - r8_ptmf_chain_fill_004197f8 */
#include "r8_ptmf_chain_fill.h"

u32 r8_ptmf_chain_fill_004197f8(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot)
{
    R8PcfHolder holder;
    R8PcfObject *object = GT_LOAD_P(R8PcfObject, slot->object);
    u32 adjust = self->first_adjust;
    u32 function = self->first_function;
    R8PcfObject *receiver = (R8PcfObject *)((u8 *)object + (u32)((s32)adjust >> 1));
    R8PcfFirstFn first_fn;
    R8PcfObject *first;
    u32 adjust2 = self->second_adjust;
    u32 function2 = self->second_function;
    R8PcfObject *receiver2;
    R8PcfSecondFn second_fn;
    R8PcfObject *second;
    if ((adjust & 1u) != 0u) {
        const R8PcfFirstSlot *s = (const R8PcfFirstSlot *)((const u8 *)GT_LOAD_P(const u8, receiver->vtable) + function);
        first_fn = GT_LOAD_FN(R8PcfFirstFn, s->fn);
    } else {
        union { u32 word; GT_FNPTR32(R8PcfFirstFn) fn; } u;
        u.word = function;
        first_fn = GT_LOAD_FN(R8PcfFirstFn, u.fn);
    }
    first = first_fn(receiver, function, object, adjust);
    receiver2 = (R8PcfObject *)((u8 *)first + (u32)((s32)adjust2 >> 1));
    if ((adjust2 & 1u) != 0u) {
        const R8PcfSecondSlot *s = (const R8PcfSecondSlot *)((const u8 *)GT_LOAD_P(const u8, receiver2->vtable) + function2);
        second_fn = GT_LOAD_FN(R8PcfSecondFn, s->fn);
    } else {
        union { u32 word; GT_FNPTR32(R8PcfSecondFn) fn; } u;
        u.word = function2;
        second_fn = GT_LOAD_FN(R8PcfSecondFn, u.fn);
    }
    second = second_fn(receiver2, first);
    r8_pcf_fill_00388564(&holder, second);
    if (out != &holder)
        r8_pcf_assign_00257ad8(out, holder.words[0]);
    return r8_pcf_release_002579ec(holder.words);
}
