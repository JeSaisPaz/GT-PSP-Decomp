/* GT PSP EBOOT 0x0017da28 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mtooltipface_0017da28(u32 *object, u32 value2, s32 value3, Arg3Object_2113fb *object4)
{
  Frame_0017da28 frame;
  s32 word;
  LocalView_p2r2_b05_00_0017da28_ptr *object_ptr;
  u32 result;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_0017a844(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017da28_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      result = 0x1220000c;
    }
    else
    {
      result = GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017da28_1, frame.slot_1c)->u32_14c;
    }
    FUN_00283eec(frame.slot_18, GenBitsF32(result));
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
    if (GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017da28_2, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017da28_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017da28_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f390);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0017da28_ptr, object_ptr->ptr_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_0017da28_1, GT_LOAD_P(Vtable_0017da28_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017da28_2, frame.slot_20)->u32_150 = 0xffffffff;
    GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017da28_2, frame.slot_20)->u32_14c = result;
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
