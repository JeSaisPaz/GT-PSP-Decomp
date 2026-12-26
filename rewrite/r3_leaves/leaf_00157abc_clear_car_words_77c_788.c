/* GT PSP EBOOT 0x00157ABC - clear car words +0x77c..+0x788 when 0x15759C holds. */
#include "r3_leaves.h"

u32 leaf_00157abc_clear_car_words_77c_788(const R3CarHolder *self)
{
    if (r3_fn_0015759c(self) != 0u) {
        GT_LOAD_P(R3CarPhysics, self->car)->word_77C = 0u;
        GT_LOAD_P(R3CarPhysics, self->car)->word_780 = 0u;
        GT_LOAD_P(R3CarPhysics, self->car)->word_784 = 0u;
        GT_LOAD_P(R3CarPhysics, self->car)->word_788 = 0u;
        return 1u;
    }
    return 0u;
}
