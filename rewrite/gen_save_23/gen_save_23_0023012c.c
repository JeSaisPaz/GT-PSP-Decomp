/* GT PSP EBOOT 0x0023012c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023012c(GenObj_save_23_arg0_068796 *value)
{
  if (GT_LOAD_P(u32, value->f_14) == 0)
  {
    return;
  }
  gen_callee_0b028b_0032a224(GT_LOAD_P(u32, value->f_14));
  return;
}
