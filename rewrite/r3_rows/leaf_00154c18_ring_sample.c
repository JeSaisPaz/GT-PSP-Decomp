/* GT PSP EBOOT 0x00154C18 - insert a sample into the 12-word ring and store its average. */
#include "r3_rows.h"

void leaf_00154c18_ring_sample(R3RingState *self, u32 sample)
{
    s32 count = self->count_5C;
    u32 sum = 0u;
    u32 base;
    u32 divisor_lo;
    u32 divisor_hi;
    u64 dividend;
    u32 quotient;
    u32 i;

    if (count < 0) {
        s32 slot = count + 12;

        self->ring_2C[slot] = sample;
        if (slot > 0) {
            for (i = 1u; i <= (u32)slot; ++i)
                sum += self->ring_2C[i];
        }
        base = (u32)slot * 25u;
        divisor_lo = (u32)slot;
        divisor_hi = (slot < 0) ? 0xFFFFFFFFu : 0u;
        self->count_5C = count + 1;
    } else {
        u32 next;

        self->ring_2C[count] = sample;
        for (i = 0u; ((s32) i) < 12; ++i)
            sum += self->ring_2C[i];
        next = (u32)count + 1u;
        if ((s32)next < 12)
            self->count_5C = (s32)next;
        else
            self->count_5C = 0;
        base = 300u;
        divisor_lo = 12u;
        divisor_hi = 0u;
    }
    dividend = (u64)sum * 3ull;
    quotient = (u32) r3_fn_0036c2b4((u32)dividend, (u32)(dividend >> 32), divisor_lo, divisor_hi);
    self->value_24 = base + quotient - 25u;
}
