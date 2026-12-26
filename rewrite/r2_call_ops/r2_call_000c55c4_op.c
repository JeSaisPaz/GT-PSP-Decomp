/* GT PSP EBOOT 0x000c55c4 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000c55c4_op(u32 value1, u32 value2, u32 value3)
{
  (void) value1;
  (void) value2;
  (void) value3;
    r2_ext_000c5544(r2_data_004df0d4, value2, value3);
    return;
}
