/* GT PSP EBOOT 0x00308cec - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_00308cec(GenObj_2c_i_arg0_cc9a8e *object, GenObj_2c_i_arg1_cd63f9 *object2, u8 value3)
{
  u32 word;
  u32 word2;
  gen_callee_00308bcc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d3b68);
  object->f_20 = 0;
  object->f_24 = 0;
  word = object2->f_0;
  word2 = object2->f_4;
  object->f_14 = value3;
  object->f_28 = word;
  object->f_2c = word2;
  GT_STORE_P(object->f_18 , gen_code_003089b8);
  object->f_30 = 0;
  object->f_1c = 0;
  return;
}
