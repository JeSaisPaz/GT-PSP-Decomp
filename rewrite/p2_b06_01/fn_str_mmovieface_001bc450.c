/* GT PSP EBOOT 0x001bc450 - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mmovieface_001bc450(u32 *object, u32 value2, s32 value3, Arg3Object_42e740 *object4)
{
  Frame_001bc450 frame;
  u32 result;
  LocalView_p2_b06_01_001bc450_ptr *object_ptr;
  (void) value2;
  if (value3 < 1)
  {
    FUN_001bae4c(&frame.slot_20, value2);   /* a0 = sp */
    if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bc450_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bc450_1, frame.slot_20)->u32_248;
    }
    FUN_00281b1c(&frame.slot_1c, result);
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
    if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bc450_1, frame.slot_18[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bc450_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bc450_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1e6c);
    }
    result = GT_LOAD_FN(Vcall_001bc450_1, GT_LOAD_P(Vtable_001bc450_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_p2_b06_01_NestedView_001bc450_1, frame.slot_18[0])->u32_248 = result;
    return FUN_002579ec(frame.slot_18);
  }
}
