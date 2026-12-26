/* GT PSP EBOOT 0x00179dbc - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mtransform_00179dbc(u32 value, u32 value2, s32 value3, Arg3Object_54e569 *object4)
{
  Frame_00179dbc frame;
  LocalView_p2r2_b05_00_00179dbc_ptr *object_ptr;
  u32 result;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_00179b50(frame.slot_20, gt_ptr_from_u32(value2));
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_0049f34c);
    }
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00179dbc_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f300);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_00179dbc_1, GT_LOAD_P(Vtable_00179dbc_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    FUN_001797fc(gt_fpu_from_bits(result), frame.slot_20[0]);
    FUN_4202_002579ec(frame.slot_20);
  }
  return;
}
