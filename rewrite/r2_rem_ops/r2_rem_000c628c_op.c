/* GT PSP EBOOT 0x000c628c - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c628c_op(u32 value1, u32 value2)
{
  (void) value1;
  if (gen_data_004e2de0 == 0)
  {
    return;
  }
  gen_callee_000c5f48(gen_arru8_004dfbd0, value2);
  return;
}
