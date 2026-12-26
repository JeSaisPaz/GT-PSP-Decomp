/* GT PSP EBOOT 0x00234fd4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00234fd4(GenObj_save_23_arg0_31bc6d *object)
{
  s32 offset;
  gen_callee_2c3490_00272acc((void *) object);
  object->f_18 = GenBitsF32((u32) 0x3f800000);
  GT_STORE_P(object->f_0 , gen_tbl_004c7088);
  offset = 0;
  object->f_14 = 0;
  object->f_1c = 0;
  object->f_20 = 0;
  object->f_24 = 0;
  object->f_2c = 0;
  object->f_28 = 0;
  object->f_38 = 0;
  object->f_3c = 0;
  object->f_48 = 0;
  object->f_4c = 0;
  object->f_40 = GenBitsF32((u32) 0xbf800000);
  object->f_30 = 0;
  object->f_d0 = 0;
  object->f_d4 = 0;
  do
  {
    offset = offset + 1;
    object->f_50 = 0;
    object = ((void *) object) + 4;
  }
  while (offset != 0x20);
  return;
}
