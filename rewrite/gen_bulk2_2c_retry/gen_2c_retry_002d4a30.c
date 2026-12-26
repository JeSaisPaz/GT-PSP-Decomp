/* GT PSP EBOOT 0x002d4a30 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d4a30(s32 value, void *value2, s32 value3)
{
  s32 offset;
  offset = gen_callee_35df27_00331f60(gt_ptr_from_u32(value));
  gen_callee_267001_002d49ec(value + offset, value2, value3 - offset);
  return;
}
