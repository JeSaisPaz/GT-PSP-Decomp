/* GT PSP EBOOT 0x0021111c - leaf helper */
#include "p2r2_b08_00.h"
void fn_str_mmenugameobjectmanager_0021111c(u32 value, u32 value2, s32 value3, Arg3Object_4a6b34 *object4)
{
  Frame_0021111c frame;
  s32 state;
  LocalView_p2r2_b08_00_0021111c_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_1eba_00210610(frame.slot_28, gt_ptr_from_u32(value2));
    if (frame.slot_28[0] == 0)
    {
      FUN_00257b7c(gen_str_004a5a6c);
    }
    object_ptr = GT_LOAD_P(LocalView_p2r2_b08_00_0021111c_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5a08);
    }
    GT_LOAD_FN(Vcall_0021111c_1, GT_LOAD_P(Vtable_0021111c_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    FUN_002102c8(frame.slot_28[0], &frame.slot_2c);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
    }
    FUN_4202_002579ec(frame.slot_28);
  }
  return;
}
