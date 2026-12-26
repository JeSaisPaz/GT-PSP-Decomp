/* GT PSP EBOOT 0x00007ad8 - leaf helper */
#include "gen_front_00.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00007ad8(float value_float, s32 value2, u32 *object3, u32 *object4)
{
  u32 value = gt_fpu_bits(value_float);
  gen_callee_003304e0(value2);
  gen_callee_00065bb4(gt_fpu_from_bits(value), value2 + 0x30, *object3, *object4);
  gen_callee_0033057c(value2);
  return;
}
