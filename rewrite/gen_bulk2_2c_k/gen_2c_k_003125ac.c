/* GT PSP EBOOT 0x003125ac - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_003125ac(GenObj_2c_k_arg0_e966a7 *object, u32 value2, u32 value3, u32 value4)
{
  gen_callee_0030d830(object);
  object->f_10 = value4;
  GT_STORE_P(object->f_0 , gen_tbl_004d50b8);
  object->f_a0 = value2;
  object->f_a4 = value3;
  return;
}
