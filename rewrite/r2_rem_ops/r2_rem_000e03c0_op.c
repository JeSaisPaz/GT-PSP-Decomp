/* GT PSP EBOOT 0x000e03c0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000e03c0_op(s32 value)
{
  gen_data_004e5c54 = value + 8;
  return;
}
