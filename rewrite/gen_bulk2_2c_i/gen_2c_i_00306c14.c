/* GT PSP EBOOT 0x00306c14 - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_00306c14(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00324dcc(gen_arru8_005433e8);
      gen_callee_00324dcc(gen_arru8_005433c0);
      gen_callee_00305738(gen_arru32_0054334c);
      gen_callee_00448598(gen_arru32_00543414);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    GT_STORE_P(gen_ptr_00543414 , gen_tbl_004d3b10);
    gen_callee_0031b878(gen_arru32_00543414);
    gen_callee_00324dc4(gen_arru8_00543394);
    gen_callee_00324dc4(gen_arru8_005433c0);
    gen_callee_00324dc4(gen_arru8_005433e8);
    return;
  }
  return;
}
