/* GT PSP EBOOT 0x001bc360 - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mmovieface_001bc360(u32 *object, u32 value2, s32 value3, Arg3Object_610482 *object4)
{
  Frame_001bc360 frame;
  s32 word;
  LocalView_p2_b06_01_001bc360_ptr *object_ptr;
  u32 result;
  (void) value2;
  if (value3 < 1)
  {
    FUN_001bae4c(&frame.slot_20, value2);   /* a0 = sp */
    if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bc360_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bc360_1, frame.slot_20)->u32_244;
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
    FUN_001bae4c(frame.slot_18, value2);   /* a0 = sp+8 */
    if (frame.slot_18[0] == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bc360_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bc360_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1e6c);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001bc360_ptr, object_ptr->ptr_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_001bc360_1_f, GT_LOAD_P(Vtable_001bc360_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    FUN_001bb568(gt_fpu_from_bits(result), frame.slot_18[0]);
    return FUN_4202_002579ec(frame.slot_18);
  }
}
