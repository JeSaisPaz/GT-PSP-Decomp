/* GT PSP EBOOT 0x001c3508 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mmanager_001c3508(u32 *object, u32 value2, s32 value3, Arg3Object_530de3 *object4)
{
  Frame_001c3508 frame;
  u32 result;
  s32 state;
  LocalView_b07_proj_r2_00_001c3508_ptr *object_ptr;
  (void) value2;
  if (0 < value3)
  {
    FUN_70d5_001c1850(&frame.slot_28, value2);
    if (frame.slot_28 == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3508_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3508_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2304);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c3508_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001c3508_1, GT_LOAD_P(Vtable_001c3508_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    result = fn_str_mgpbdata_6831_001c277c(frame.slot_28, &frame.slot_2c);
    FUN_00281b1c(&frame.slot_24, result);
    if (object != (&frame.slot_24))
    {
      FUN_70d5_00257ad8(object, frame.slot_24);
    }
    FUN_002579ec(&frame.slot_24);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
    }
    FUN_4202_002579ec(&frame.slot_28);
  }
  return;
}
