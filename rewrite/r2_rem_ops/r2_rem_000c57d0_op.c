/* GT PSP EBOOT 0x000c57d0 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000c57d0_op(u32 value1, u32 value2)
{
  (void) value1;
  (void) value2;
    fn_str_tiretread_000c5630(r2_data_004dfbd0, value2);
    return;
}
