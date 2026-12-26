/* GT PSP EBOOT 0x000c3d44 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000c3d44_op(void)
{
    r2_ext_000c3c40(1, 0xffff);
    return;
}
