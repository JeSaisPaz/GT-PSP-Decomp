/* GT PSP EBOOT 0x00084370 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00084370(GenObj_front_08_arg0_39ed9b *object, u32 value2, u32 value3, u32 value4)
{
  GT_STORE_P(object->f_0 , gen_tbl_004bd8e0);
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  object->f_14 = value2;
  object->f_24 = value4;
  object->f_20 = value3;
  object->f_18 = 0;
  object->f_1c = 0;
  gen_callee_ce6a5e_003a41b4(&object->f_8, 0x10);
  return;
}
