/* GT PSP EBOOT 0x001bcda8 - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmovieface_001bcda8(u32 value, u32 value2, s32 value3, Arg3Object_fab341 *object4)
{
  Frame_001bcda8 frame;
  u32 result;
  s32 state;
  LocalView_p2_b06_01_001bcda8_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (1 < value3)
  {
    FUN_0670_001bae4c(gt_u32_from_ptr(&frame.slot_2c), value2);
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bcda8_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1e6c);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001bcda8_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001bcda8_1, GT_LOAD_P(Vtable_001bcda8_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_28, object_ptr);
    if (frame.slot_2c == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bcda8_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bcda8_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1e6c);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001bcda8_ptr, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_001bcda8_2, GT_LOAD_P(Vtable_001bcda8_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    FUN_001ba874(frame.slot_2c, result, GT_LOAD_P(u8, frame.slot_28[0]));
    if (((GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28[0]) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc), frame.slot_30);
    }
    FUN_4202_002579ec(&frame.slot_2c);
  }
  return;
}
