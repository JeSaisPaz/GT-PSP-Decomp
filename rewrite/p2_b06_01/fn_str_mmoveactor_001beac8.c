/* GT PSP EBOOT 0x001beac8 - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mmoveactor_001beac8(u32 *object, u32 value2, s32 value3, Arg3Object_9e40ff *object4)
{
  Frame_001beac8 frame;
  s32 word;
  LocalView_p2_b06_01_001beac8_ptr *object_ptr;
  u32 result;
  (void) value2;
  if (value3 < 1)
  {
    FUN_70d5_001be238(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001beac8_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a2164);
      result = 0x24020001;
    }
    else
    {
      result = GT_LOAD_P(LocalView_p2_b06_01_NestedView_001beac8_1, frame.slot_20)->u32_90;
    }
    FUN_00283eec(&frame.slot_1c, GenBitsF32(result));
    if (object != (&frame.slot_1c))
    {
      FUN_00257ad8(object, frame.slot_1c);
    }
    FUN_002579ec(&frame.slot_1c);
    return FUN_002579ec(&frame.slot_20);
  }
  else
  {
    FUN_70d5_001be238(frame.slot_18, value2);
    if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001beac8_1, frame.slot_18[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a2164);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001beac8_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001beac8_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2138);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001beac8_ptr, object_ptr->ptr_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_001beac8_1, GT_LOAD_P(Vtable_001beac8_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    GT_LOAD_P(LocalView_p2_b06_01_NestedView_001beac8_1, frame.slot_18[0])->u32_90 = result;
    return FUN_002579ec(frame.slot_18);
  }
}
