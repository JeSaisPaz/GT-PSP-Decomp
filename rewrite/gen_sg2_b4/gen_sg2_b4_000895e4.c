/* GT PSP EBOOT 0x000895e4 - leaf helper */
#include "gen_sg2_b4.h"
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

void gen_sg2_b4_000895e4(GenObj_sg2_b4_arg0_5c0941 *value, void *value2, u16 *object3, s32 value4)
{
  GenFrame_000895e4 frame;
  u16 result;
  GenObj_sg2_b4_000895e4_ptr *entry;
  GenObj_sg2_b4_000895e4_ptr2 *entry2;
  s32 result2;
  s32 state;
  u32 word;
  s32 offset;
  s32 offset2;
  float fvalue;
  float fvalue2;
  u32 result3;
  GenObj_sg2_b4_GenObjNest_000895e4_1 *handle;
  if (0 < value4)
  {
    offset2 = 0;
    do
    {
      result = *object3;
      entry = gen_callee_98e7f1_000d6788(GT_LOAD_P(GenObj_sg2_b4_000895e4_ptr2, value->f_4), result);
      result3 = entry->f_0;
      entry2 = gen_callee_efb40f_0009014c(GT_LOAD_P(GenObj_sg2_b4_000895e4_ptr2, value->f_c));
      if (entry2->f_0_s32 == 1)
      {
        result2 = gen_callee_494c9c_000d2218(value2, 0);
        fvalue2 = gt_fpu_cvt_s_w(result2);
        result2 = gen_callee_494c9c_000d2218(value2, 1);
        entry2 = gen_callee_42ab6c_000d8d28(GT_LOAD_P(GenObj_sg2_b4_000895e4_ptr2, value->f_4), result);
        state = GT_LOAD_FN(GenVfn_000895e4_1, GT_LOAD_P(GenVt_000895e4_ptr2, entry2->f_0)->f_8c)(entry2);
        if (0 < state)
        {
          frame.f_50 = 1;
          handle = (void *) GT_LOAD_P(GenObj_sg2_b4_000895e4_ptr2, value->f_4);
          offset = 0;
          while (1)
          {
            entry2 = gen_callee_42ab6c_000d8d28(handle, result);
            GT_LOAD_FN(GenVfn_000895e4_2, GT_LOAD_P(GenVt_000895e4_ptr2, entry2->f_0)->f_a0)(entry2, &frame.f_60, offset);
            fvalue = (float) gen_callee_1314d0_fixde92a6_000cec8c(gt_fpu_from_bits(result3), GT_LOAD_P(GenObj_sg2_b4_000895e4_ptr2, value->f_4)->f_61c, &frame.f_60);
            if (fvalue2 <= fvalue)
            {
              if (gt_fpu_cvt_s_w(result2) < fvalue)
              {
                frame.f_50 = 0;
              }
            }
            else
            {
              frame.f_50 = 0;
            }
            if (state == (offset + 1))
              break;
            handle = (void *) GT_LOAD_P(GenObj_sg2_b4_000895e4_ptr2, value->f_4);
            offset = offset + 1;
          }

          if (frame.f_50 == 0)
            goto label_1;
        }
        entry2 = gen_callee_42ab6c_000d8d28(GT_LOAD_P(GenObj_sg2_b4_000895e4_ptr2, value->f_4), result);
        GT_LOAD_FN(GenVfn_000895e4_3, GT_LOAD_P(GenVt_000895e4_ptr2, entry2->f_0)->f_24)(&frame.f_60, entry2);
        result2 = entry->f_74 + gt_fpu_trunc_w(GenMulF(GenDivF(GenSqrtF(GenAddF(GenAddF(GenMulF(frame.f_60, frame.f_60), GenMulF(frame.f_5c, frame.f_5c)), GenMulF(frame.f_58, frame.f_58))), 0.2777778f), 50.0f));
        result3 = gen_callee_d9b6ea_000d72c8(GT_LOAD_P(GenObj_sg2_b4_000895e4_ptr2, value->f_4), result);
        gen_callee_5c0dc3_00088228(value, entry, result2, result3);
        *GT_LOAD_P(u8, GT_LOAD_P(GenObj_sg2_b4_000895e4_ptr2, value->f_4)->f_618) = 0;
        gen_callee_fda5ca_00089088(value, value2, result, result2, 0);
      }
      label_1:
      offset2 = offset2 + 1;

      object3 = (u16 *) (((u8 *) object3) + 2);
    }
    while (value4 != offset2);
  }
  return;
}
