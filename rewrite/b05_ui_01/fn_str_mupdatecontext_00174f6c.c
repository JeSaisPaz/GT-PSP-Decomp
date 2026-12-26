/* GT PSP EBOOT 0x00174f6c - leaf helper */
#include "b05_ui_01.h"
void fn_str_mupdatecontext_00174f6c(u8 *object, u32 value2, s32 value3, Arg3Object_cd8424 *object4)
{
  Frame_00174f6c frame;
  s16 word;
  u16 result;
  s32 value;
  LocalView_b05_ui_01_00174f6c_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_00174000(frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_b05_ui_01_NestedView_00174f6c_1, frame.slot_1c[0]) == 0)
    {
      FUN_00257b7c(gen_str_0049ef94);
      word = 0x2026;
    }
    else
    {
      word = GT_LOAD_P(LocalView_b05_ui_01_NestedView_00174f6c_1, frame.slot_1c[0])->s16_174;
    }
    FUN_00281b1c(&frame.slot_20, (s32) word);
    if (((void *) object) != (&frame.slot_20))
    {
      FUN_70d5_00257ad8(object, frame.slot_20);
    }
    FUN_002579ec(&frame.slot_20);
    FUN_002579ec(frame.slot_1c);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_00174000(frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_b05_ui_01_NestedView_00174f6c_1, frame.slot_1c[0]) == 0)
    {
      FUN_00257b7c(gen_str_0049ef94);
      object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00174f6c_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00174f6c_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      value = 0;
    }
    else
    {
      value = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00174f6c_ptr, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_00174f6c_1, GT_LOAD_P(Vtable_00174f6c_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_b05_ui_01_NestedView_00174f6c_1, frame.slot_1c[0])->s16_174 = result;
    FUN_002579ec(frame.slot_1c);
  }
  return;
}
