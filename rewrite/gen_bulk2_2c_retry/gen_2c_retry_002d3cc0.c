/* GT PSP EBOOT 0x002d3cc0 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d3cc0(GenObj_2c_retry_arg0_adcefa *object)
{
  u32 *handle;
  s32 offset;
  offset = 0;
  handle = &object->f_4;
  GT_STORE_P(object->f_0 , gen_tbl_004d2fc8);
  object->f_2c = 200;
  object->f_38 = GenBitsF32((u32) 0x3f800000);
  object->f_24 = 0;
  object->f_28 = 0;
  object->f_30 = 0;
  object->f_34 = GenBitsF32((u32) 0x3f800000);
  object->f_3c = 0;
  object->f_40 = 0;
  object->f_44 = 0;
  do
  {
    offset = offset + 1;
    gen_callee_7e8501_002d3ca0(handle);
    handle = ((void *) handle) + 16;
    object->f_4 = 0;
    object = ((void *) object) + 0x10;
  }
  while (offset != 2);
  return;
}
