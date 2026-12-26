/* GT PSP EBOOT 0x002045b0 - leaf helper */
#include "p2_b08_00.h"
void fn_str_mcolorface_002045b0(u32 *object, u32 value2, s32 value3, Arg3Object_e9b317 *object4)
{
  Frame_002045b0 frame;
  s32 word;
  u32 result;
  LocalView_p2_b08_00_002045b0_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_00204228(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_p2_b08_00_NestedView_002045b0_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_004a50c0);
      result = 0x3c03004e;
    }
    else
    {
      result = GT_LOAD_P(LocalView_p2_b08_00_NestedView_002045b0_1, frame.slot_1c)->u32_1a0;
    }
    FUN_00281b1c(frame.slot_18, (result & 0xff) >> 6);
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
    FUN_70d5_00204228(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_p2_b08_00_NestedView_002045b0_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a50c0);
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002045b0_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002045b0_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a50b8);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_002045b0_ptr, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_002045b0_1, GT_LOAD_P(Vtable_002045b0_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_p2_b08_00_NestedView_002045b0_1, frame.slot_20)->u32_1a0 = (GT_LOAD_P(LocalView_p2_b08_00_NestedView_002045b0_1, frame.slot_20)->u32_1a0 & 0xffffff3f) | ((result & 3) << 6);
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
