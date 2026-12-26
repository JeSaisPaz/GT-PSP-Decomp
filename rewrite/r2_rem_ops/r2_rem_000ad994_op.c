/* GT PSP EBOOT 0x000ad994 - adapted Range 2 operation */
#include "r2_rem_ops.h"
s32 r2_rem_000ad994_op(R2B04ObjC *self, u32 value2, void *object3)
{
    return r2_tail_000ad6e0(GT_LOAD_P(void, self->ptr_4), value2, object3);
}
