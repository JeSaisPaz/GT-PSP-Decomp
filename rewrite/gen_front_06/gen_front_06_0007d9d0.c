/* GT PSP EBOOT 0x0007d9d0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0007d9d0(GenObj_front_06_arg0_f64613 *value, u32 value2)
{
  s32 state;
  if ((value->f_16ec << 0x1d) < 0)
  {
    state = gen_callee_72e781_00067120(gt_ptr_from_u32(value2));
    if (state != 0)
    {
      return 0;
    }
    state = gen_callee_001723_00067aec(value2);
    if (state != 0)
    {
      return 0;
    }
    value->f_16ec_u32 = value->f_16ec_u32 & 0xfffffffb;
  }
  if (value->f_16f0 < 0)
  {
    return 0;
  }
  return 1;
}
