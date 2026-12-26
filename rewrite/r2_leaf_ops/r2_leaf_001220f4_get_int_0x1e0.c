/* GT PSP EBOOT 0x001220f4 - true tail call to 0x0012379c. */
#include "r2_leaf_ops.h"

u32 r2_leaf_001220f4_get_int_0x1e0(GenTailObj_001220f4 *value)
{
    (void)value;
    return r2_tailcallee_001220f4_0012379c(value->f_1e0);
}
