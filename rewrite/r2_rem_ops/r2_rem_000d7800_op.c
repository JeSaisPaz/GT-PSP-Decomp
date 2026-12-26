/* GT PSP EBOOT 0x000d7800 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000d7800_op(R2B02ObjE *self)
{
    return (u8) (self->u8_58c);
}
