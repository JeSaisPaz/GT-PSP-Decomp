/* GT PSP EBOOT 0x00375698 - leaf helper */
#include "p2_b13_01.h"
u32 gen_p2_b13_01_00375698(Arg0Object_a884fb *object)
{
  u8 word;
  s32 offset;
  u32 result;
  offset = object->u32_4;
  object->u32_4 = offset + (-1);
  if ((offset + (-1)) < 0)
  {
    result = FUN_00377298(object);
    return result;
  }
  word = GT_LOAD_P(LocalView_p2_b13_01_NestedView_00375698_1, object->ptr_0)->u8_0;
  GT_STORE_P(object->ptr_0 , GT_LOAD_P(LocalView_p2_b13_01_NestedView_00375698_1, object->ptr_0) + 1);
  return (u32) word;
}
