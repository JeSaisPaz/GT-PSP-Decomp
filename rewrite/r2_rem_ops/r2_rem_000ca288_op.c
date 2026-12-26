/* GT PSP EBOOT 0x000ca288 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000ca288_op(R2B07ObjB *self)
{
    u8 flag;
    flag = 0;
    if (GT_LOAD_P(R2B07ObjC, self->ptr_4) != 0) {
        flag = GT_LOAD_P(R2B07ObjC, self->ptr_4)->u8_27;
    }
    return (u8) (flag);
}
