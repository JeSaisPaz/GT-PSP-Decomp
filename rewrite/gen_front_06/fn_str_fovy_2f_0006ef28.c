/* GT PSP EBOOT 0x0006ef28 - leaf helper */
#include "gen_front_06.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_fovy_2f_0006ef28(GenObj_front_06_arg0_a3bde8 *value, u32 value2)
{
  float fvalue;
  u64 result;
  u64 result2;
  u64 result3;
  u64 result4;
  u64 result5;
  u64 result6;
  u64 result7;
  u64 result8;
  u64 result9;
  u64 result10;
  result = gen_callee_c521c0_0036cf28(gt_fpu_from_bits(value->f_20));
  result2 = gen_callee_f6c8b6_0036cf28(value->f_24);
  result3 = gen_callee_f6c8b6_0036cf28(value->f_28);
  fvalue = value->f_10;
  gen_callee_681ed0_00392b54(value2, gen_str_0049b8f4, (s32) result, (s32) (((u64) result) >> 0x20), (s32) result2, (s32) (((u64) result2) >> 0x20), (s32) result3, (s32) (((u64) result3) >> 0x20));
  result4 = gen_callee_c521c0_0036cf28(gt_fpu_from_bits(value->f_2c));
  result7 = gen_callee_f6c8b6_0036cf28(value->f_30);
  result9 = gen_callee_f6c8b6_0036cf28(value->f_34);
  gen_callee_681ed0_00392b54(value2, gen_str_0049b910, (s32) result4, (s32) (((u64) result4) >> 0x20), (s32) result7, (s32) (((u64) result7) >> 0x20), (s32) result9, (s32) (((u64) result9) >> 0x20));
  result5 = gen_callee_c521c0_0036cf28(gt_fpu_from_bits(value->f_38));
  result8 = gen_callee_f6c8b6_0036cf28(value->f_3c);
  result10 = gen_callee_f6c8b6_0036cf28(value->f_40);
  gen_callee_681ed0_00392b54(value2, gen_str_0049b92c, (s32) result5, (s32) (((u64) result5) >> 0x20), (s32) result8, (s32) (((u64) result8) >> 0x20), (s32) result10, (s32) (((u64) result10) >> 0x20));
  result6 = gen_callee_c521c0_0036cf28(fvalue);
  gen_callee_522738_00392b54(value2, gen_str_0049b948, (s32) result6, (s32) (((u64) result6) >> 0x20));
  return;
}
