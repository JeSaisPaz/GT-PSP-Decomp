/* GT PSP EBOOT 0x00092970 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00092970(GenObj_front_08_arg0_9124d7 *object, u32 value2, u32 value3)
{
  gen_callee_2e6e26_00094ee8(object);
  GT_STORE_P(object->f_0 , gen_tbl_004bdf60);
  object->f_68 = 0xffffffff;
  object->f_58 = value2;
  object->f_5c = value3;
  object->f_60 = 0;
  object->f_6c = 0;
  gen_callee_005d8e_00091d88(((void *) object) + 0x70);
  object->f_a8 = 0;
  object->f_a9 = 0;
  object->f_ac = 0;
  object->f_b0 = 0;
  gen_callee_005d8e_00091d88(((void *) object) + 0xb4);
  object->f_f8 = 1;
  object->f_fc = 0;
  object->f_ec = 0;
  object->f_f0 = 0;
  object->f_f4 = 0;
  return;
}
