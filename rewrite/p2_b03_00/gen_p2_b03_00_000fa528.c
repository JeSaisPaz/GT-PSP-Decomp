/* GT PSP EBOOT 0x000fa528 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000fa528(Arg0Object_411810 *object, s32 value2)
{
  u32 word;
  u32 result;
  u32 call_result;
  LocalView_p2_b03_00_000fa528_tmp4 *object_ptr;
  LocalView_p2_b03_00_000fa528_tmp5 *item_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fa528_tmp4, object->ptr_0);
  if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000fa528_1, object_ptr->ptr_28) != 0)
  {
    word = GT_LOAD_P(LocalView_p2_b03_00_NestedView_000fa528_1, object_ptr->ptr_28)->u32_18;
    item_ptr = 0;
    if (value2 < ((s32) ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18))))
    {
      if (GT_LOAD_P(LocalView_p2_b03_00_000fa528_tmp5, object_ptr->ptr_20) != 0)
      {
        item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b03_00_000fa528_tmp5, object_ptr->ptr_20)->voidptr_48);
      }
      result = FUN_001036f0(GT_LOAD_P(LocalView_p2_b03_00_NestedView_000fa528_1, object_ptr->ptr_28), value2);
      call_result = FUN_00103694(GT_LOAD_P(LocalView_p2_b03_00_000fa528_tmp4, object->ptr_0)->u32_28, 1);
      result = FUN_003cb6f4(result, call_result);
      item_ptr->u32_64 = result;
    }
  }
  return;
}
