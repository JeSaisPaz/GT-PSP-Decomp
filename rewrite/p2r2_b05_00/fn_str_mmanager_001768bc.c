/* GT PSP EBOOT 0x001768bc - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mmanager_001768bc(u32 *object, u32 value2, s32 value3, Arg3Object_a2f639 *object4)
{
  Frame_001768bc frame;
  u32 result;
  s32 state;
  LocalView_p2r2_b05_00_001768bc_ptr *object_ptr;
  (void) value2;
  if (0 < value3)
  {
    FUN_001c5c34(&frame.slot_28);
    if (frame.slot_28 == 0)
    {
      FUN_00257b7c(gen_str_0049f268);
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_001768bc_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_001768bc_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001768bc_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001768bc_1, GT_LOAD_P(Vtable_001768bc_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    result = fn_str_mgpbdata_001c277c(frame.slot_28, &frame.slot_2c);
    FUN_00281b1c(&frame.slot_24, result);
    if (object != (&frame.slot_24))
    {
      FUN_00257ad8(object, frame.slot_24);
    }
    FUN_002579ec(&frame.slot_24);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
    }
    FUN_4202_002579ec(&frame.slot_28);
  }
  return;
}
