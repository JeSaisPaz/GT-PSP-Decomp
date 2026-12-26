/* GT PSP EBOOT 0x0014C714 - clear two bytes then set them from bit_index mask (when < 12). */
#include "r3_batch.h"

void batch_0014c714_set_two_bytes(u32 bit_index, R3BytePair *out)
{
    u32 bit = 1u << (bit_index & 31u);
    out->first_00 = 0u;
    out->second_01 = 0u;
    if (!(bit_index < 12u))
        return;
    if ((bit & 0x81u) != 0u) {
        out->second_01 = 1u;
        return;
    }
    if ((bit & 0xF7Cu) != 0u) {
        out->second_01 = 1u;
        out->first_00 = 1u;
        return;
    }
    if ((bit & 2u) != 0u)
        out->first_00 = 1u;
}
