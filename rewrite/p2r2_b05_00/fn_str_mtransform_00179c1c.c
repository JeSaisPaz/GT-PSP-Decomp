/* GT PSP EBOOT 0x00179c1c - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mtransform_00179c1c(u32 value, u32 value2, s32 value3, Arg3Object_d1dc03 *object4)
{
  Frame_00179c1c frame;
  LocalView_p2r2_b05_00_00179c1c_ptr *object_ptr;
  float value_f;
  float scale_f;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    FUN_00179b50(frame.slot_30, gt_ptr_from_u32(value2));
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_0049f34c);
    }
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00179c1c_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f300);
    }
    value_f = GT_LOAD_FN(Vcall_00179c1c_1, GT_LOAD_P(Vtable_00179c1c_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00179c1c_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f300);
    }
    scale_f = GT_LOAD_FN(Vcall_00179c1c_1, GT_LOAD_P(Vtable_00179c1c_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    FUN_00179704(value_f, scale_f, frame.slot_30[0]);
    FUN_4202_002579ec(frame.slot_30);
  }
  return;
}
