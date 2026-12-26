/* GT PSP EBOOT 0x0032e880 - leaf helper */
#include "gen_bulk2_2c_s.h"

s32 gen_2c_s_0032e880(GenObj_2c_s_arg0_f4e3eb *object)
{
  u32 result;
  GT_STORE_P(object->f_0 , gen_tbl_004d6730);
  object->f_4 = 0;
  object->f_8 = 0;
  result = gen_callee_0032d8e4(0x2c00);
  object->f_c = 0;
  object->f_18 = result;
  object->f_14 = 0;
  object->f_d = 0;
  object->f_e = 0;
  object->f_f = 0;
  object->f_10 = 0;
  object->f_11 = 0;
  object->f_12 = 0;
  object->f_13 = 0;
  return result;
}
