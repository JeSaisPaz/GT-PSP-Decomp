/* GT PSP EBOOT 0x001c3418 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mmanager_001c3418(u32 value, u32 value2, s32 value3, Arg3Object_18d961 *object4)
{
  Frame_001c3418 frame;
  s32 state;
  LocalView_b07_proj_r2_00_001c3418_ptr *object_ptr;
  FnPtr_001c3418_ptr2 word;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_001c1850(frame.slot_28, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(LocalView_b07_proj_r2_00_001c3418_obj1, frame.slot_28[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
    }
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3418_ptr, object4->ptr_0);
    word = GT_LOAD_FN(FnPtr_001c3418_ptr2, GT_LOAD_P(Vtable_001c3418_obj1, GT_LOAD_P(LocalView_b07_proj_r2_00_001c3418_obj1, frame.slot_28[0])->ptr_0)->ptr_108);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2304);
    }
    GT_LOAD_FN(Vcall_001c3418_1, GT_LOAD_P(Vtable_001c3418_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    (*word)(GT_LOAD_P(LocalView_b07_proj_r2_00_001c3418_obj1, frame.slot_28[0]), &frame.slot_2c);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
    }
    FUN_002579ec(frame.slot_28);
  }
  return;
}
