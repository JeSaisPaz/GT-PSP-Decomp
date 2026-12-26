/* GT PSP EBOOT 0x001c08e4 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c08e4(Arg0Object_ef3fdb *object, u32 value2, u32 value3, u32 value4)
{
  (void) value3;
  Frame_001c08e4 frame;
  float value_f;
  s32 result;
  s32 call_result;
  s32 out_value;
  frame.slot_30 = 0.0f;
  frame.slot_2c = 0.0f;
  frame.slot_28 = 0.0f;
  frame.slot_24 = 0.0f;
  GT_LOAD_FN(Vcall_001c08e4_1, GT_LOAD_P(Vtable_001c08e4_object, object->ptr_0)->ptr_148)(object, &frame.slot_30, value2, gt_ptr_from_u32(value4));
  value_f = GenAddF(frame.slot_30, 0.5f);
  out_value = gt_fpu_trunc_w(GenAddF(frame.slot_2c, 0.5f));
  result = gt_fpu_trunc_w(frame.slot_28);
  call_result = gt_fpu_trunc_w(frame.slot_24);
  FUN_00354874(0x77);
  FUN_00354978(gt_fpu_trunc_w(value_f), out_value, result, call_result);
  FUN_00355838();
  return;
}
