/* GT PSP EBOOT 0x00384b64 - leaf helper */
#include "gen_bulk2_33_o.h"

void gen_33_o_00384b64(GenObj_33_o_arg0_194eec *object, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  gen_callee_0031a334(object, value2, value3);
  GT_STORE_P(object->f_0 , gen_tbl_004b8d78);
  object->f_14 = 0;
  gen_callee_0031a1c0(object);
  return;
}
