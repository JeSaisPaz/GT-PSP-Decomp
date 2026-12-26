/* GT PSP EBOOT 0x0008a7bc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008a7bc(GenObj_front_08_arg0_da3158 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7)
{
  GT_STORE_P(object->f_0 , gen_tbl_004bdb78);
  object->f_4 = value2;
  object->f_8 = value3;
  object->f_c = value4;
  object->f_10 = value5;
  object->f_14 = value6;
  object->f_18 = value7;
  object->f_34 = 0;
  object->f_1c = 0;
  object->f_20 = 0;
  object->f_24 = 0;
  object->f_28 = 0;
  object->f_2c = 0;
  return;
}
