/* GT PSP EBOOT 0x0013C218 - apply a signed kind byte to the car mode and forward the flag bytes. */
#include "r3_rows.h"

void leaf_0013c218_apply_parameter(R3CarHolder *self, const R3ParamArg_0013c218 *arg, u32 third)
{
    R3CarPhysics *object = GT_LOAD_P(R3CarPhysics, self->car);
    s32 kind = object->mode_03;
    s32 source = arg->value_01;

    if (kind == 2) {
        object->byte_04 = 0u;
    } else if (kind == 4 || kind == 0) {
        object->byte_04 = (u8)source;
    }
    r3_fn_00154b94(self, arg->flag_0B != 0 ? 1u : 0u);
    r3_fn_00157b58(self, third & 0xFFu);
}
