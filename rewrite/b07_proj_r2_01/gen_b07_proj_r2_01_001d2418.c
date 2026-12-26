/* GT PSP EBOOT 0x001d2418 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d2418(float fvalue, float fvalue2, Arg2Object_b3f976 *object, u32 value2, s32 handle, u32 value4, u32 value5, u32 value6)
{
  FUN_00161984(object, value2, handle, value4);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c5628);
  object->u32_24 = handle;
  if (handle != 0)
  {
    FUN_00257a08(handle);
  }
  object->f32_38 = fvalue2;
  object->u32_28 = value4;
  object->u32_2c = value5;
  object->u32_30 = value6;
  object->f32_34 = fvalue;
  return;
}
