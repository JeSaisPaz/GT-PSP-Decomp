/* GT PSP EBOOT 0x0030d71c - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_0030d71c(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00324d34(gen_arru8_00543468);
      gen_callee_0044885c(gen_arru32_0054345c);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    GT_STORE_P(gen_ptr_0054345c , gen_tbl_004d3d50);
    gen_callee_0031bd74(gen_arru32_0054345c);
    gen_callee_00324be0(gen_arru8_00543468);
    return;
  }
  return;
}
