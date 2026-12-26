/* GT PSP EBOOT 0x00112468 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00112468_op(u32 value1, void *object2)
{
  (void) value1;
  (void) object2;
    r2_ext_00112408(r2_data_004ee05c, object2);
    return;
}
