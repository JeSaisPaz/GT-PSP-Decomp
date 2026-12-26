/* GT PSP EBOOT 0x0031ff3c - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031ff3c(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_0044bbc4(gen_arru32_00564c8c);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    GT_STORE_P(gen_ptr_00564c8c , gen_tbl_004d55f0);
    gen_callee_0031b878(gen_arru32_00564c8c);
    return;
  }
  return;
}
