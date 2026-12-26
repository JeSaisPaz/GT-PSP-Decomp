/* GT PSP EBOOT 0x000c7320 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c7320_op(void)
{
  if (gen_data_004e2de0 == 0)
  {
    return;
  }
  gen_callee_000c726c(gen_arru8_004dfbd0);
  return;
}
