/* GT PSP EBOOT 0x003d6dac - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d6dac(u32 value, GenObj_3d_a_arg1_52e45d *value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  GT_STORE_P(value2->f_8 , gen_tbl_004c17b0);
  gen_callee_002ee0e8(&value2->f_8);
  gen_callee_00360654(value2);
  return;
}
