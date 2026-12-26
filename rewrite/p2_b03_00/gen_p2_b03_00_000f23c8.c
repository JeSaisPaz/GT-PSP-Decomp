/* GT PSP EBOOT 0x000f23c8 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f23c8(float value_float, float value2_float, float fvalue3, Arg3Object_7bc5f7 *object4)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  u32 result;
  float value_f;
  u64 call_result;
  u64 out_value;
  u64 status_value;
  u64 op_result;
  u64 computed;
  u64 response;
  u64 outcome;
  u64 return_value;
  u32 sum_value;
  value_f = GenMulF(fvalue3, fvalue3);
  object4->u32_0 = value;
  object4->u32_4 = value2;
  object4->f32_10 = GenAddF(fvalue3, fvalue3);
  call_result = FUN_0036cf28(GenMulF(fvalue3, value_f));
  status_value = FUN_0036d394((s32) call_result, (s32) (((u64) call_result) >> 0x20), 0x54442d18, 0x400921fb);
  op_result = FUN_0036d394((s32) status_value, (s32) (((u64) status_value) >> 0x20), 0, 0x40100000);
  computed = FUN_0036d720((s32) op_result, (s32) (((u64) op_result) >> 0x20), 0, 0x40080000);
  out_value = FUN_0036cf28(value_float);
  response = FUN_0036d394((s32) computed, (s32) (((u64) computed) >> 0x20), (s32) out_value, (s32) (((u64) out_value) >> 0x20));
  result = gt_fpu_bits(FUN_0036dec8((s32) response, (s32) (((u64) response) >> 0x20)));
  object4->u32_8 = result;
  outcome = FUN_0036cf28(value_f);
  return_value = FUN_0036d394((s32) outcome, (s32) (((u64) outcome) >> 0x20), 0x54442d18, 0x400921fb);
  sum_value = gt_fpu_bits(FUN_0036dec8((s32) return_value, (s32) (((u64) return_value) >> 0x20)));
  object4->u32_c = sum_value;
  return;
}
