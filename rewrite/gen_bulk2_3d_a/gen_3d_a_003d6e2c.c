/* GT PSP EBOOT 0x003d6e2c - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d6e2c(GenObj_3d_a_arg0_194eec *object, u32 value2)
{
  gen_callee_0031a2d4(object, value2);
  GT_STORE_P(object->f_0 , gen_tbl_004c1690);
  object->f_14 = 0;
  gen_callee_0031a1c0(object);
  return;
}
