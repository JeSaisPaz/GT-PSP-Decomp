/* GT PSP EBOOT 0x002fc66c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002fc66c(GenObj_2c_retry_arg0_d55c04 *value, void *value2, s32 value3, u32 value4, u32 value5)
{
  GenFrame_002fc66c frame;
  u32 word;
  u32 result;
  GenObj_2c_retry_002fc66c_tmp3 *entry;
  u64 result2;
  frame.f_30 = gen_callee_3cc013_00441f08(value4, value5);
  frame.f_84 = frame.f_30;
  gen_callee_cbac7c_00442184(frame.f_7c, (s32) frame.f_30, (s32) (((u64) frame.f_30) >> 0x20));
  entry = ((void *) (((void *) GT_LOAD_P(GenObj_2c_retry_002fc66c_tmp3, value->f_d8)) + (value3 * 0x200))) + 0x80;
  word = entry->f_1fc;
  for (GT_STORE_P(frame.f_90 , entry); ((void *) (((void *) entry) + (((word & 0xfff) >> 8) * 0x10))) != GT_LOAD_P(GenObj_2c_retry_002fc66c_tmp3, frame.f_90); GT_STORE_P(frame.f_90 , ((GenObj_2c_retry_002fc66c_tmp3 *) ((void *) GT_LOAD_P(GenObj_2c_retry_002fc66c_tmp3, frame.f_90) + 0x10))))
  {
    result = gen_callee_df6bf2_00441d84(&frame.f_90);
    result2 = gen_callee_b5d329_00441f1c(frame.f_7c, result);
    frame.f_8c = result2;
    frame.f_30 = result2;
    gen_callee_ca3bc5_00442a5c(value2, (s32) result2, (s32) (((u64) result2) >> 0x20));
    value2 = ((void *) value2) + 0x10;
  }

  return (entry->f_1fc & 0xfff) >> 8;
}
