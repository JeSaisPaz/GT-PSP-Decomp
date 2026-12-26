/* GT PSP EBOOT 0x000fa620 - leaf helper */
#include "p2_b03_00.h"
s32 gen_p2_b03_00_000fa620(Arg0Object_f040e2 *object, u32 value2)
{
  s32 offset;
  LocalView_p2_b03_00_000fa620_tmp2 *object_ptr;
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000fa620_2, GT_LOAD_P(LocalView_p2_b03_00_000fa620_tmp2, object->ptr_0)->ptr_20) != 0)
  {
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b03_00_NestedView_000fa620_3, GT_LOAD_P(LocalView_p2_b03_00_NestedView_000fa620_2, GT_LOAD_P(LocalView_p2_b03_00_000fa620_tmp2, object->ptr_0)->ptr_20)->ptr_48)->voidptr_18);
    if (object_ptr == 0)
    {
      return -1;
    }
    offset = FUN_002f5500(object_ptr, value2);
    if (offset != 0)
    {
      return (((s32) ((u32) ((offset - object_ptr->s32_30) >> 4) * 0xaaaaaaabu))) / 2;
    }
  }
  return 0;
}
