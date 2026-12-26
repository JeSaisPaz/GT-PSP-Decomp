/* GT PSP EBOOT 0x001024d8 - leaf helper */
#include "p2r8_b04_00.h"
u32 p2r8_p2r8_b04_00_001024d8(Arg0Object_e1578e *object, Arg1Object_9c8077 *value2, u32 value3, Arg3Object_6367e4 *object4, s32 value5, u32 value6_word)
{
  u8 value6 = (u8) value6_word;
  LocalView_p2r8_b04_00_001024d8_tmp *object_ptr;
  u32 result;
  u32 call_result;
  void *cursor;
  s32 state;
  (void) value3;
  state = FUN_00102398(object);
  call_result = 0;
  if ((state != 0) && (value2->s32_4 != 0))
  {
    FUN_00105928(value2, value5 + 8);
    if (value6 == '\0')
    {
      object_ptr = GT_LOAD_P(LocalView_p2r8_b04_00_001024d8_tmp, object->ptr_0);
    }
    else
    {
      FUN_00105998(value2, value5 + 4);
      object_ptr = GT_LOAD_P(LocalView_p2r8_b04_00_001024d8_tmp, object->ptr_0);
    }
    value2->u32_1c = object_ptr->u32_13c;
    value2->u32_20 = GT_LOAD_P(LocalView_p2r8_b04_00_001024d8_tmp, object->ptr_0)->u32_14c;
    cursor = GT_LOAD_P(LocalView_p2r8_b04_00_001024d8_tmp, object->ptr_0);
    result = GT_LOAD_FN(Vcall_001024d8_1, GT_LOAD_P(Vtable_001024d8_object4, object4->ptr_0)->ptr_5c)(object4);
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b04_00_NestedView_001024d8_2, GT_LOAD_P(LocalView_p2r8_b04_00_001024d8_tmp, object->ptr_0)->ptr_14)->voidptr_48);
    call_result = FUN_003ced74(((result & 0xff) >> 7) ^ 1, object_ptr->u32_28, object_ptr->u32_38);
    FUN_001059b8(cursor + 0x28, call_result);
    FUN_002eddc8(value2->u32_4, cursor + 0x1c, 0x189);
    object_ptr = GT_LOAD_P(LocalView_p2r8_b04_00_001024d8_tmp, object->ptr_0);
    if (object_ptr->s32_68 == 0)
    {
      cursor = GT_LOAD_P(void, object_ptr->voidptr_84);
    }
    else
    {
      FUN_002eddc8(value2->u32_4, ((void *) object_ptr) + 0x64, 0x60000);
      object_ptr = GT_LOAD_P(LocalView_p2r8_b04_00_001024d8_tmp, object->ptr_0);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_84);
    }
    if (cursor != 0)
    {
      FUN_002eddc8(value2->u32_4, ((void *) object_ptr) + 0x80, 0x20);
      object_ptr = GT_LOAD_P(LocalView_p2r8_b04_00_001024d8_tmp, object->ptr_0);
    }
    FUN_00101ae4(object_ptr->u32_14);
    object_ptr = GT_LOAD_P(LocalView_p2r8_b04_00_001024d8_tmp, object->ptr_0);
    if (object_ptr->s32_e8 == 0)
    {
      cursor = GT_LOAD_P(void, object_ptr->voidptr_cc);
    }
    else
    {
      FUN_002eddc8(value2->u32_c, ((void *) object_ptr) + 0xe4, 8);
      object_ptr = GT_LOAD_P(LocalView_p2r8_b04_00_001024d8_tmp, object->ptr_0);
      cursor = GT_LOAD_P(void, object_ptr->voidptr_cc);
    }
    call_result = 1;
    if (cursor != 0)
    {
      FUN_002eddc8(value2->u32_c, ((void *) object_ptr) + 0xc8, 0x20);
      call_result = 1;
    }
  }
  return call_result;
}
