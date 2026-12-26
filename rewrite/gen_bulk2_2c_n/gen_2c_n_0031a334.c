/* GT PSP EBOOT 0x0031a334 - leaf helper */
#include "gen_bulk2_2c_n.h"

void gen_2c_n_0031a334(GenObj_2c_n_arg0_abeeee *object, u32 value2, u8 value3)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5370);
  GT_STORE_P(object->f_8 , object);
  GT_STORE_P(object->f_4 , GT_LOAD_P(void, gen_ptr_005733e8));
  GT_STORE_P(gen_ptr_005733e8 , &object->f_4);
  object->f_10 = value3;
  object->f_c = value2;
  gen_callee_0031a1c0(object);
  return;
}
