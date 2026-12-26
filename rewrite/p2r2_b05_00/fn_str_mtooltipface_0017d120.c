/* GT PSP EBOOT 0x0017d120 - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_mtooltipface_0017d120(u32 *object, u32 value2, s32 value3, Arg3Object_731548 *object4)
{
  Frame_0017d120 frame;
  s32 state;
  LocalView_p2r2_b05_00_0017d120_ptr *object_ptr;
  float value_f;
  u32 word;
  (void) value2;
  if (value3 < 1)
  {
    FUN_70d5_0017a844(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017d120_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      value_f = 6.632298e-39f;
    }
    else
    {
      value_f = GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017d120_1, frame.slot_1c)->f32_160;
    }
    FUN_00281b1c(frame.slot_18, value_f <= 0.0f);
    if (object != frame.slot_18)
    {
      FUN_8cdc_00257ad8(object, frame.slot_18[0]);
    }
    FUN_002579ec(frame.slot_18);
    return FUN_002579ec(&frame.slot_1c);
  }
  else
  {
    FUN_70d5_0017a844(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017d120_2, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017d120_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017d120_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f390);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0017d120_ptr, object_ptr->ptr_0);
    }
    state = GT_LOAD_FN(Vcall_0017d120_1, GT_LOAD_P(Vtable_0017d120_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    word = 0;
    if (state == 0)
    {
      word = 0x3f800000;
    }
    GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017d120_2, frame.slot_20)->u32_160 = word;
    return FUN_002579ec(&frame.slot_20);
  }
}
