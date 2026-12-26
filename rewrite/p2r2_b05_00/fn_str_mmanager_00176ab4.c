/* GT PSP EBOOT 0x00176ab4 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mmanager_00176ab4(u32 value, u32 value2, s32 value3, Arg3Object_c3ba31 *object4)
{
  Frame_00176ab4 frame;
  s32 state;
  LocalView_p2r2_b05_00_00176ab4_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    FUN_001c5c34(&frame.slot_24);
    if (frame.slot_24 == 0)
    {
      FUN_00257b7c(gen_str_0049f268);
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00176ab4_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00176ab4_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00176ab4_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_00176ab4_1, GT_LOAD_P(Vtable_00176ab4_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_28, object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00176ab4_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00176ab4_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_00176ab4_1, GT_LOAD_P(Vtable_00176ab4_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    fn_str_mgpbdata_001c4c70(frame.slot_24, &frame.slot_28, &frame.slot_2c);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_2f);
    }
    if (((GT_LOAD_P(u8, frame.slot_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_28) + (-0xc), &frame.slot_30);
    }
    FUN_4202_002579ec(&frame.slot_24);
  }
  return;
}
