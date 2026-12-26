/* GT PSP EBOOT 0x000a4bc8 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000a4bc8_op(R2B05ObjA *self, void *object2)
{
    if (self->s32_c == 0) {
        return;
    }
    r2_ext_00151358(self->s32_c, object2);
    return;
}
