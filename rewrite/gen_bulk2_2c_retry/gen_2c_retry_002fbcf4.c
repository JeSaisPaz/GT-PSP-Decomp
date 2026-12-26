/* GT PSP EBOOT 0x002fbcf4 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002fbcf4(GenObj_2c_retry_arg0_98b1ee *value)
{
  GenFrame_002fbcf4 frame;
  u32 word;
  u32 result;
  GenObj_2c_retry_002fbcf4_tmp3 *entry;
  GenObj_2c_retry_002fbcf4_tmp4 *entry2;
  u64 result2;
  frame.f_50 = gen_callee_027f75_00441f08(value, ((void *) value) + 0x20);
  frame.f_c0 = frame.f_50;
  gen_callee_cbac7c_00442184(frame.f_9c, (s32) frame.f_50, (s32) (((u64) frame.f_50) >> 0x20));
  value->f_98 = GenBitsF32((u32) 0x7f7fffff);
  value->f_a0 = GenBitsF32((u32) 0x7f7fffff);
  value->f_9c = GenBitsF32((u32) 0x7f7fffff);
  value->f_a4 = GenBitsF32((u32) 0xff7fffff);
  value->f_ac = GenBitsF32((u32) 0xff7fffff);
  value->f_a8 = GenBitsF32((u32) 0xff7fffff);
  entry = GT_LOAD_P(GenObj_2c_retry_002fbcf4_tmp3, value->f_d8);
  entry2 = ((void *) entry) + 0x80;
  GT_STORE_P(frame.f_40 , ((void *) entry2) + (((u32) entry->f_7e) * 0x200));
  if (entry2 != GT_LOAD_P(void, frame.f_40))
  {
    word = entry->f_27c;
    while (1)
    {
      for (GT_STORE_P(frame.f_dc , entry2); ((void *) (((void *) entry2) + (((word & 0xfff) >> 8) * 0x10))) != GT_LOAD_P(GenObj_2c_retry_002fbcf4_tmp4, frame.f_dc); GT_STORE_P(frame.f_dc , ((GenObj_2c_retry_002fbcf4_tmp4 *) ((void *) GT_LOAD_P(GenObj_2c_retry_002fbcf4_tmp4, frame.f_dc) + 0x10))))
      {
        result = gen_callee_df6bf2_00441d84(&frame.f_dc);
        result2 = gen_callee_b5d329_00441f1c(frame.f_9c, result);
        frame.f_c8 = result2;
        frame.f_50 = result2;
        gen_callee_a6bb31_00442a5c(&frame.f_ac, (s32) result2, (s32) (((u64) result2) >> 0x20));
        frame.f_b8 = frame.f_ac;
        frame.f_b4 = frame.f_a8;
        frame.f_b0 = frame.f_a4;
        result2 = gen_callee_cf3adc_00441e6c(&value->f_98, &frame.f_b8);
        frame.f_d0 = result2;
        frame.f_50 = result2;
        gen_callee_84ad42_00442594(&value->f_98, (s32) result2, (s32) (((u64) result2) >> 0x20));
        result2 = gen_callee_90413e_00441e58(((void *) value) + 0xa4, &frame.f_b8);
        frame.f_d8 = result2;
        frame.f_50 = result2;
        gen_callee_d51911_0044253c(((void *) value) + 0xa4, (s32) result2, (s32) (((u64) result2) >> 0x20));
      }

      if (GT_LOAD_P(void, frame.f_40) == (((void *) entry2) + 0x200))
        break;
      word = entry2->f_3fc;
      entry2 = ((void *) entry2) + 0x200;
    }

  }
  return;
}
