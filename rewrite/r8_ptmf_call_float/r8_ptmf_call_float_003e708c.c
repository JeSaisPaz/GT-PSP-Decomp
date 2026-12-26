/* GT PSP EBOOT 0x003e708c - r8_ptmf_call_float_003e708c */
#include "r8_ptmf_call_float.h"

void r8_ptmf_call_float_003e708c(R8PcallfSelf24 *self, const R8PcallfBaseBox *holder, u32 argument)
{
    R8PcallfObject *base = GT_LOAD_P(R8PcallfObject, holder->object);
    u32 adjust = self->first_adjust;
    u32 function = self->first_function;
    R8PcallfObject *receiver = (R8PcallfObject *)((u8 *)base + (u32)((s32)adjust >> 1));
    R8PcallfFirstFn first_fn;
    R8PcallfObject *result;
    u32 second_adjust, second_function;
    R8PcallfObject *receiver2;
    R8PcallfTailFn target;
    float converted;
    if ((adjust & 1u) != 0u) {
        const R8PcallfFirstSlot *s = (const R8PcallfFirstSlot *)((const u8 *)GT_LOAD_P(const u8, receiver->vtable) + function);
        first_fn = GT_LOAD_FN(R8PcallfFirstFn, s->fn);
    } else {
        union { u32 word; GT_FNPTR32(R8PcallfFirstFn) fn; } u;
        u.word = function;
        first_fn = GT_LOAD_FN(R8PcallfFirstFn, u.fn);
    }
    result = first_fn(receiver, base, function, adjust);
    second_adjust = self->second_adjust;
    second_function = self->second_function;
    receiver2 = (R8PcallfObject *)((u8 *)result + (u32)((s32)second_adjust >> 1));
    if ((second_adjust & 1u) != 0u) {
        const R8PcallfSecondSlot *s = (const R8PcallfSecondSlot *)((const u8 *)GT_LOAD_P(const u8, receiver2->vtable) + second_function);
        target = GT_LOAD_FN(R8PcallfTailFn, s->fn);
    } else {
        union { u32 word; GT_FNPTR32(R8PcallfTailFn) fn; } u;
        u.word = second_function;
        target = GT_LOAD_FN(R8PcallfTailFn, u.fn);
    }
    converted = r8_pcallf_convert_003885d4(argument);
    target(receiver2, converted);
}
