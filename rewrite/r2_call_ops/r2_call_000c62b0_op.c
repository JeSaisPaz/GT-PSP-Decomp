/* GT PSP EBOOT 0x000c62b0 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000c62b0_op(u32 value1, u32 value2, u32 value3)
{
  (void) value1;
  (void) value2;
  (void) value3;
    r2_ext_000c55d0(r2_data_004dfbd0, value2, value3);
    return;
}
