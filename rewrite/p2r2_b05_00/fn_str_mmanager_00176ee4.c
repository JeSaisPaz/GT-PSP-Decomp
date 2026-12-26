/* GT PSP EBOOT 0x00176ee4 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mmanager_00176ee4(u32 *object, u32 value2, s32 value3, Arg3Object_f48e3a *object4)
{
  Frame_00176ee4 frame;
  s32 state;
  LocalView_p2r2_b05_00_00176ee4_ptr *object_ptr;
  (void) value2;
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00176ee4_ptr, object4->ptr_0);
    frame.slot_24 = 0;
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    GT_LOAD_FN(Vcall_00176ee4_1, GT_LOAD_P(Vtable_00176ee4_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_20, object_ptr);
    FUN_001c5c34(&frame.slot_28);
    if (frame.slot_28 == 0)
    {
      FUN_6c6e_00257b7c(gen_str_0049f268, GT_LOAD_P(u8, frame.slot_20[0]));
    }
    state = FUN_001c0c20(frame.slot_28, GT_LOAD_P(u8, frame.slot_20[0]), &frame.slot_24);
    FUN_4202_002579ec(&frame.slot_28);
    if (state != 0)
    {
      FUN_8505_00240d9c(&frame.slot_2c, state, frame.slot_24, 1);
      if (object != (&frame.slot_2c))
      {
        FUN_00257ad8(object, frame.slot_2c);
      }
      FUN_002579ec(&frame.slot_2c);
    }
    if (((GT_LOAD_P(u8, frame.slot_20[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_20[0]) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_20[0]) + (-0xc), frame.slot_30);
    }
  }
  return;
}
