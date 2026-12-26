/* GT PSP EBOOT 0x001232f4 - true tail call to 0x00121ba4. */
#include "r2_leaf_ops.h"

u32 r2_leaf_001232f4_op(GenTailObj_001232f4 *value)
{
    (void)value;
    return r2_tailcallee_001232f4_00121ba4(((void *)value + 8148));
}
