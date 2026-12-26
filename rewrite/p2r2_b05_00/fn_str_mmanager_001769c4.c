/* GT PSP EBOOT 0x001769c4 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mmanager_001769c4(u32 value, u32 value2, s32 value3, Arg3Object_d51781 *object4)
{
  Frame_001769c4 frame;
  s32 state;
  LocalView_p2r2_b05_00_001769c4_ptr *object_ptr;
  FnPtr_001769c4_ptr2 word;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_001c5c34(frame.slot_28);
    if (GT_LOAD_P(LocalView_p2r2_b05_00_001769c4_obj1, frame.slot_28[0]) == 0)
    {
      FUN_00257b7c(gen_str_0049f268);
    }
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_001769c4_ptr, object4->ptr_0);
    word = GT_LOAD_FN(FnPtr_001769c4_ptr2, GT_LOAD_P(Vtable_001769c4_obj1, GT_LOAD_P(LocalView_p2r2_b05_00_001769c4_obj1, frame.slot_28[0])->ptr_0)->ptr_108);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    GT_LOAD_FN(Vcall_001769c4_1, GT_LOAD_P(Vtable_001769c4_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    (*word)(GT_LOAD_P(LocalView_p2r2_b05_00_001769c4_obj1, frame.slot_28[0]), &frame.slot_2c);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
    }
    FUN_002579ec(frame.slot_28);
  }
  return;
}
