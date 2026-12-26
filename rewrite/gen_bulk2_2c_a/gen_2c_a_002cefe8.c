/* GT PSP EBOOT 0x002cefe8 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cefe8(GenObj_2c_a_arg0_3978aa *object)
{
  object->f_e = 0xffff;
  object->f_6 = 0xffff;
  object->f_8 = 0xffff;
  object->f_a = 0;
  object->f_c = 0xffff;
  object->f_4 = 0xffff;
  GT_STORE_P(object->f_0 , gen_tbl_004d2c70);
  gen_callee_002d1ebc(((void *) object) + 0x14);
  object->f_1c = 0;
  gen_callee_002d1ebc(((void *) object) + 0x44);
  object->f_50 = 0x3f800000;
  object->f_4c = 0;
  object->f_54 = 0;
  object->f_20 = 0;
  object->f_24 = 0x4c088344;
  object->f_28 = 0;
  object->f_2c = 0;
  object->f_34 = 0;
  object->f_30 = 0;
  object->f_38 = 0;
  object->f_40 = 0;
  object->f_3c = 0;
  object->f_78 = 0;
  return;
}
