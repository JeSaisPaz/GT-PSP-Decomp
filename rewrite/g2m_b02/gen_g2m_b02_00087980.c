/* GT PSP EBOOT 0x00087980 - leaf helper */
#include "g2m_b02.h"
u32 gen_g2m_b02_00087980(Arg0Object_3732d6 *value, u32 value2, u32 value3, s32 value4, u32 value5)
{
  Frame_00087980 frame;
  u32 result;
  s32 state;
  u32 call_result;
  u64 out_value;
  frame.slot_9c = GenDivF(gt_fpu_cvt_s_w(value4), 1000.0f);
  frame.slot_b0[0] = 0x13;
  frame.slot_a8 = value2;
  frame.slot_a4 = value3;
  frame.slot_a0 = value5;
  out_value = FUN_000d5c70(value->u32_4);
  call_result = (u32) (out_value >> 0x20);
  result = (u32) out_value;
  state = FUN_0036ae4c(result, call_result, 0, 0);
  if (state < 1)
  {
    frame.slot_98 = (float) FUN_0036af68((result & 1) | ((u32) (out_value >> 1)), (s32) ((out_value >> 1) >> 0x20));
    frame.slot_98 = GenAddF(frame.slot_98, frame.slot_98);
  }
  else
  {
    frame.slot_98 = (float) FUN_0036af68(result, call_result);
  }
  frame.slot_98 = GenDivF(frame.slot_98, 1000.0f);
  return FUN_0008f6a4(GT_LOAD_P(void, value->voidptr_18), frame.slot_b0);
}
