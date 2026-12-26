/* GT PSP EBOOT 0x0017c870 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mtooltipface_0017c870(u32 *object, u32 value2, s32 value3, Arg3Object_703979 *object4)
{
  Frame_0017c870 frame;
  s8 state;
  s32 status;
  LocalView_p2r2_b05_00_0017c870_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_0017a844(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c870_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      state = '!';
    }
    else
    {
      state = GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c870_1, frame.slot_1c)->s8_124;
    }
    FUN_00281b1c(frame.slot_18, state != '\0');
    if (object != frame.slot_18)
    {
      FUN_8cdc_00257ad8(object, frame.slot_18[0]);
    }
    FUN_002579ec(frame.slot_18);
    FUN_002579ec(&frame.slot_1c);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_0017a844(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c870_2, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017c870_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017c870_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f390);
      status = 0;
    }
    else
    {
      status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0017c870_ptr, object_ptr->ptr_0);
    }
    status = GT_LOAD_FN(Vcall_0017c870_1, GT_LOAD_P(Vtable_0017c870_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c870_2, frame.slot_20)->u8_1b4 = 1;
    GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c870_2, frame.slot_20)->u8_124 = status != 0;
    GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017c870_2, frame.slot_20)->u8_125 = status != 0;
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
