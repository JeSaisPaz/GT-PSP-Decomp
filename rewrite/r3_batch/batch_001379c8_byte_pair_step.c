/* GT PSP EBOOT 0x001379C8 - step a byte pair (high pointer a0, low pointer a1). */
#include "r3_batch.h"

void batch_001379c8_byte_pair_step(u8 *high, u8 *low)
{
    u8 h = *high;
    u8 l = *low;
    if (h < l)
        return;
    if (h != 0xFFu) {
        *low = (u8)(h + 1u);
        return;
    }
    if (l != 0u) {
        *high = (u8)(l - 1u);
        return;
    }
    *high = 0xFFu;
}
