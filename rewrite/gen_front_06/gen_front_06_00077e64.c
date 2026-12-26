/* GT PSP EBOOT 0x00077e64 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00077e64(GenObj_front_06_arg0_906d7e *object)
{
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004bbe58);
  offset = 0;
  object->f_14 = 0;
  do
  {
    offset = offset + 1;
    object->f_4 = GenBitsF32((u32) 0x3f800000);
    object = (void *) (&object->f_4);
  }
  while (offset != 4);
  return;
}
