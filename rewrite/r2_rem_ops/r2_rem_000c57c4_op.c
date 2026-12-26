/* GT PSP EBOOT 0x000c57c4 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c57c4_op(u32 value, u32 value2)
{
  (void) value;
  gen_data_004dfbe4 = value2;
  return;
}
