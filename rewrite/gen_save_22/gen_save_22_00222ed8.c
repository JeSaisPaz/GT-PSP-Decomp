/* GT PSP EBOOT 0x00222ed8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00222ed8(GenObj_save_22_arg0_8d8667 *value)
{
  s32 state;
  gen_callee_340e1e_003304e0(gt_u32_from_ptr(value));
  state = value->f_28;
  value->f_28_u32 = 0;
  gen_callee_bdf83c_0033057c(value);
  if (state == 0)
  {
    return;
  }
  gen_callee_1573db_0031799c(state);
  return;
}
