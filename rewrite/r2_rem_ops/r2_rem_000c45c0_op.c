/* GT PSP EBOOT 0x000c45c0 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c45c0_op(u32 value1, u32 value2)
{
  (void) value1;
  if (gen_data_004d9208 == 0)
  {
    return;
  }
  gen_callee_000c4330(gen_arrs32_004df0d4, value2);
  return;
}
