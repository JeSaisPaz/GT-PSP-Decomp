/* GT PSP EBOOT 0x0013C52C - map a signed kind byte to a mode, run the shift-light switch, copy +0xD. */
#include "r3_rows.h"

void leaf_0013c52c_set_shift_light(R3CarHolder *self, const R3ParamArg_0013c52c *arg)
{
    s32 kind = arg->kind_04;
    u32 mode = 1u;

    if (kind == 2) {
        mode = 2u;
    } else if (kind < 3) {
        mode = kind == 0 ? 0u : 1u;
    } else if (kind == 3) {
        mode = 3u;
    } else if (kind == 4) {
        mode = 4u;
    }
    r3_fn_0014e5d4(self, mode);
    GT_LOAD_P(R3CarPhysics, self->car)->byte_0B = arg->value_0D;
}
