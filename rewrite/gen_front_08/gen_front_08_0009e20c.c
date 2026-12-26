/* GT PSP EBOOT 0x0009e20c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_0009e20c(GenObj_front_08_arg0_055bcb *value, u32 value2, s32 value3)
{
  s32 offset;
  (void) value2;
  gen_callee_32bb91_00149b6c(value->f_54, value2, gt_ptr_from_u32(value3));
  offset = gen_callee_cf9b5a_0009d954();
  return value3 + offset;
}
