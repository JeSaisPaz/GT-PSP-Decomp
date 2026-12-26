/* GT PSP EBOOT 0x0035c864 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_33_retry_0035c864(u32 value, void *value2, void *value3)
{
  s32 state;
  (void) value;
  state = gen_callee_abac14_00377b64(value2, value3);
  return (state >> 0x1e) | ((u32) (state != 0));
}
