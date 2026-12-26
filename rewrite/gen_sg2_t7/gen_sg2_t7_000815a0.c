/* GT PSP EBOOT 0x000815a0 - leaf helper */
#include "gen_sg2_t7.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_t7_000815a0(GenObj_sg2_t7_arg0_2b6895 *value)
{
  GenFrame_000815a0 frame;
  s16 state;
  s32 offset;
  GenObj_sg2_t7_000815a0_fval *entry;
  s32 offset2;
  float *handle;
  float *handle2;
  s32 offset3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  value->f_9a = 0;
  if ((value->f_40 != 0) && ((GT_LOAD_P(GenObj_sg2_t7_GenObjNest_000815a0_1, value->f_44)->f_28 = GT_LOAD_P(GenObj_sg2_t7_GenObjNest_000815a0_1, value->f_44)->f_28 & 0xfffffffe, 0 < value->f_7a)))
  {
    GT_LOAD_P(GenObj_sg2_t7_GenObjNest_000815a0_1, value->f_44)->f_28 = GT_LOAD_P(GenObj_sg2_t7_GenObjNest_000815a0_1, value->f_44)->f_28 | 1;
    frame.f_50[2] = -3.4028235e+38f;
    frame.f_50[5] = 3.4028235e+38f;
    frame.f_50[0] = -3.4028235e+38f;
    frame.f_50[1] = -3.4028235e+38f;
    frame.f_50[3] = 3.4028235e+38f;
    frame.f_50[4] = 3.4028235e+38f;
    if (0 < value->f_7a)
    {
      offset3 = 0;
      do
      {
        offset = gen_callee_c92b87_000814dc(value, frame.f_50 + 6, offset3);
        if (offset == 0)
        {
          state = value->f_7a;
        }
        else
        {
          offset = 0;
          do
          {
            fvalue2 = GenBitsF32((u32) (frame.f_50 + 6)[offset]);
            offset2 = offset + 3;
            handle2 = frame.f_50 + offset;
            fvalue = GenAddF(fvalue2, 1.2f);
            fvalue3 = *handle2;
            offset = offset + 1;
            fvalue2 = GenSubF(fvalue2, 1.2f);
            if (fvalue <= fvalue3)
            {
              fvalue = fvalue3;
            }
            *handle2 = fvalue;
            fvalue = GenBitsF32((u32) gt_fpu_trunc_w(frame.f_50[offset2]));
            if (fvalue <= fvalue2)
            {
              fvalue2 = fvalue;
            }
            frame.f_50[offset2] = fvalue2;
          }
          while (offset != 3);
          state = value->f_7a;
        }
        offset3 = offset3 + 1;
      }
      while (offset3 < state);
    }
    handle2 = &value->f_9c;
    offset3 = 0;
    do
    {
      offset = 0;
      handle = handle2;
      do
      {
        offset2 = 0;
        entry = (void *) handle;
        do
        {
          fvalue = GenBitsF32((u32) gt_fpu_trunc_w(frame.f_50[3]));
          if (offset3 == 0)
          {
            fvalue = GenBitsF32((u32) gt_fpu_trunc_w(frame.f_50[0]));
          }
          entry->f_0 = fvalue;
          fvalue = GenBitsF32((u32) gt_fpu_trunc_w(frame.f_50[4]));
          if (offset == 0)
          {
            fvalue = GenBitsF32((u32) gt_fpu_trunc_w(frame.f_50[1]));
          }
          entry->f_4 = fvalue;
          fvalue = GenBitsF32((u32) gt_fpu_trunc_w(frame.f_50[5]));
          if (offset2 == 0)
          {
            fvalue = GenBitsF32((u32) gt_fpu_trunc_w(frame.f_50[2]));
          }
          entry->f_8 = fvalue;
          offset2 = offset2 + 1;
          entry = ((void *) entry) + 0xc;
          value->f_9a = value->f_9a + 1;
        }
        while (offset2 != 2);
        offset = offset + 1;
        handle = handle + 6;
      }
      while (offset != 2);
      offset3 = offset3 + 1;
      handle2 = handle2 + 12;
    }
    while (offset3 != 2);
  }
  return;
}
