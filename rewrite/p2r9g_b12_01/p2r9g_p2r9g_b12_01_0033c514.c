/* GT PSP EBOOT 0x0033c514 - leaf helper */
#include "p2r9g_b12_01.h"
u32 p2r9g_p2r9g_b12_01_0033c514(Arg0Object_76006c *object, Arg1Object_66917b *object2, u32 value3)
{
  s32 state;
  u16 word;
  u32 value;
  s32 data_word;
  s32 field_value;
  s32 raw_word;
  LocalView_p2r9g_b12_01_0033c514_ptr2 *object_ptr;
  LocalView_p2r9g_b12_01_0033c514_ptr2 *item_ptr;
  u8 *object2_bytes = (u8 *) object2;
  u8 *object_bytes = (u8 *) object;
  state = GT_LOAD_FN(Vcall_0033c514_2, GT_LOAD_P(Vtable_0033c514_object, object->ptr_0)->ptr_9c)(object, object2, gt_ptr_from_u32(value3));
  value = 0;
  if (state != 0)
  {
    object->s32_944 = object2->s32_0;
    if (((s8) object2->u8_4) != '\0')
    {
      state = GT_LOAD_FN(Vcall_0033c514_1, GT_LOAD_P(Vtable_0033c514_obj1, ((LocalView_p2r9g_b12_01_0033c514_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_54)(GT_LOAD_P(void, object->voidptr_b0), 0x4e9b, 0, 1);
      if (state < 0)
      {
        return 0;
      }
      FUN_00332018(((void *) object) + 0x990, 0, 0x348);
      FUN_00378830(((void *) object) + 0x998, object2_bytes + 5, 0x20);
      item_ptr = (LocalView_p2r9g_b12_01_0033c514_ptr2 *) (object2_bytes + 0x25);
      object_ptr = ((void *) object) + 0x9b8;
      if (((((u32) ((__UINTPTR_TYPE__) item_ptr)) | ((u32) ((__UINTPTR_TYPE__) object_ptr))) & 3) == 0)
      {
        do
        {
          state = item_ptr->s32_4;
          data_word = item_ptr->s32_8;
          field_value = item_ptr->s32_c;
          object_ptr->s32_0 = item_ptr->s32_0;
          item_ptr = ((void *) item_ptr) + 0x10;
          object_ptr->s32_4 = state;
          object_ptr->s32_8 = data_word;
          object_ptr->s32_c = field_value;
          object_ptr = ((void *) object_ptr) + 0x10;
        }
        while (((void *) item_ptr) != ((s32 *) (object2_bytes + 0x225)));
        word = (u16) object2->s32_22c;
      }
      else
      {
        do
        {
          state = item_ptr->s32_0;
          data_word = item_ptr->s32_4;
          field_value = item_ptr->s32_8;
          raw_word = item_ptr->s32_c;
          item_ptr = ((void *) item_ptr) + 0x10;
          object_ptr->s32_0 = state;
          object_ptr->s32_4 = data_word;
          object_ptr->s32_8 = field_value;
          object_ptr->s32_c = raw_word;
          object_ptr = (LocalView_p2r9g_b12_01_0033c514_ptr2 *) (((u8 *) object_ptr) + 16);
        }
        while (((void *) item_ptr) != ((s32 *) (object2_bytes + 0x225)));
        word = (u16) object2->s32_22c;
      }
      object->u16_bd0 = 1;
      object->u16_bce = word;
    }
    FUN_003304e0((Arg0Object_76006c *) (object_bytes + 300));
    FUN_0033c2e4(object, (Arg0Object_76006c *) (object_bytes + 3000), 0xffffffff, 1, 0);
    FUN_0033057c((Arg0Object_76006c *) (object_bytes + 300));
    value = 1;
    object->u8_ba = 1;
    object->u8_b6 = 1;
    object->s32_93c = 0;
    object->u8_b7 = 1;
  }
  return value;
}
