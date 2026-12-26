/* GT PSP EBOOT 0x00179cec - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mtransform_00179cec(u32 value, u32 value2, s32 value3, Arg3Object_59ee36 *object4)
{
  Frame_00179cec frame;
  LocalView_p2r2_b05_00_00179cec_ptr *object_ptr;
  u32 result;
  u32 call_result;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    FUN_00179b50(frame.slot_30, gt_ptr_from_u32(value2));
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_0049f34c);
    }
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00179cec_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f300);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_00179cec_1, GT_LOAD_P(Vtable_00179cec_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00179cec_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f300);
    }
    call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_00179cec_1, GT_LOAD_P(Vtable_00179cec_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    FUN_001797f4(gt_fpu_from_bits(result), gt_fpu_from_bits(call_result), frame.slot_30[0]);
    FUN_4202_002579ec(frame.slot_30);
  }
  return;
}
