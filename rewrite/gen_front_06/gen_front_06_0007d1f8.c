/* GT PSP EBOOT 0x0007d1f8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007d1f8(GenObj_front_06_arg0_e5e5d7 *object)
{
  object->f_2c = 0;
  object->f_38 = object->f_38 & 0xfffffffc;
  object->f_28 = 0;
  GT_STORE_P(object->f_20 , gen_tbl_004bd3c0);
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  object->f_30 = 0;
  object->f_34 = 0;
  return;
}
