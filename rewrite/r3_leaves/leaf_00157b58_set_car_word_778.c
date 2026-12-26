/* GT PSP EBOOT 0x00157B58 - set car word +0x778 when 0x15759C holds. */
#include "r3_leaves.h"

void leaf_00157b58_set_car_word_778(R3CarHolder *self, u32 on)
{
    if (r3_fn_0015759c(self) != 0u) {
        GT_LOAD_P(R3CarPhysics, self->car)->word_778 = 0u;
        if ((on & 0xFFu) != 0u)
            GT_LOAD_P(R3CarPhysics, self->car)->word_778 = 1u;
    }
}
