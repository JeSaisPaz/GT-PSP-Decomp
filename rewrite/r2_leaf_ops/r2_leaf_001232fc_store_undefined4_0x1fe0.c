/* GT PSP EBOOT 0x001232fc - true tail call to 0x00121b68. */
#include "r2_leaf_ops.h"

void r2_leaf_001232fc_store_undefined4_0x1fe0(GenTailObj_001232fc *value, u32 value2)
{
    (void)value;
    (void)value2;
    r2_tailcallee_001232fc_00121b68(((void *)value + 8148), value2);
    return;
}
