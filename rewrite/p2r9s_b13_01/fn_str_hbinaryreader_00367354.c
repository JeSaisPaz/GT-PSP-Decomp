/* GT PSP EBOOT 0x00367354 - leaf helper */
#include "p2r9s_b13_01.h"
float fn_str_hbinaryreader_00367354(float fvalue, float fvalue2)
{
  u8 word;
  u32 state;
  s32 index;
  u32 offset;
  s32 delta;
  s32 distance;
  s32 result;
  s32 status;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float correction_f;
  u32 result_bits;
  value_f = GenBitsF32(gt_fpu_bits(fvalue2) & 0x7fffffffU);
  ratio_f = GenBitsF32(gt_fpu_bits(fvalue) & 0x7fffffffU);
  if (gt_fpu_bits(value_f) == 0)
  {
    return gen_fdata_004b240c;
  }
  if (gt_fpu_bits(ratio_f) < 0x7f800001U)
  {
    if (gt_fpu_bits(value_f) < 0x7f800001U)
    {
      status = 0;
      if (((s32) gt_fpu_bits(fvalue) < 0) && ((status = 2, gt_fpu_bits(value_f) < 0x4b800000U)))
      {
        status = 0;
        if ((0x3f7fffffU < gt_fpu_bits(value_f)) && ((state = 0x96 - (((s32) gt_fpu_bits(value_f)) >> 0x17), offset = gt_fpu_bits(value_f) >> (state & 0x1f), gt_fpu_bits(value_f) == (offset << (state & 0x1f)))))
        {
          status = 2 - (offset & 1);
        }
      }
      else
        if (gt_fpu_bits(value_f) == 0x7f800000U)
      {
        if (gt_fpu_bits(ratio_f) == 0x3f800000U)
        {
          return GenSubF(fvalue2, fvalue2);
        }
        if (gt_fpu_bits(ratio_f) < 0x3f800001U)
        {
          if ((s32) gt_fpu_bits(fvalue2) < 0)
          {
            return GenNegF(fvalue2);
          }
          return 0.0f;
        }
        if ((s32) gt_fpu_bits(fvalue2) < 0)
        {
          return 0.0f;
        }
        return fvalue2;
      }
      if (gt_fpu_bits(value_f) == 0x3f800000U)
      {
        if ((s32) gt_fpu_bits(fvalue2) < 0)
        {
          fvalue = GenDivF(gen_fdata_004b240c, fvalue);
        }
      }
      else
        if (gt_fpu_bits(fvalue2) == 0x40000000U)
      {
        fvalue = GenMulF(fvalue, fvalue);
      }
      else
      {
        if ((gt_fpu_bits(fvalue2) == 0x3f000000U) && (((s32) gt_fpu_bits(fvalue)) > -1))
        {
          return FUN_00368020(fvalue);
        }
        weight_f = fvalue2;
        scale_f = FUN_003623a4(fvalue);
        if (((gt_fpu_bits(ratio_f) == 0x7f800000U) || (gt_fpu_bits(ratio_f) == 0)) || (gt_fpu_bits(ratio_f) == 0x3f800000U))
        {
          if ((s32) gt_fpu_bits(fvalue2) < 0)
          {
            scale_f = GenDivF(gen_fdata_004b240c, scale_f);
          }
          word = ((s32) gt_fpu_bits(fvalue)) < 0;
          fvalue = scale_f;
          if (word)
          {
            if ((gt_fpu_bits(ratio_f) == 0x3f800000U) && (status == 0))
            {
              fvalue = GenDivF(GenSubF(scale_f, scale_f), GenSubF(scale_f, scale_f));
            }
            else
            {
              fvalue = GenNegF(scale_f);
              if (status != 1)
              {
                fvalue = scale_f;
              }
            }
          }
        }
        else
          if ((((s32) gt_fpu_bits(fvalue)) < 0) && (status == 0))
        {
          fvalue = GenDivF(GenSubF(fvalue, fvalue), GenSubF(fvalue, fvalue));
        }
        else
        {
          if (gt_fpu_bits(value_f) < 0x4d000001U)
          {
            delta = 0;
            if (gt_fpu_bits(ratio_f) < 0x800000U)
            {
              delta = -0x18;
              ratio_f = GenMulF(scale_f, gen_fdata_004b242c);
            }
            delta = delta + (((s32) gt_fpu_bits(ratio_f)) >> 0x17);
            state = gt_fpu_bits(ratio_f) & 0x7fffffU;
            value_f = GenBitsF32(state | 0x3f800000U);
            result = delta + (-0x7f);
            index = 0;
            distance = 0;
            if (0x1cc471 < ((s32) state))
            {
              index = 1;
              distance = 0x200000;
              if (0x5db3d6 < ((s32) state))
              {
                value_f = GenBitsF32(gt_fpu_bits(value_f) - 0x800000U);
                result = delta + (-0x7e);
                index = 0;
                distance = 0;
              }
            }
            time_f = gen_arru8_00492230[index];
            delta_f = GenDivF(gen_fdata_004b240c, GenAddF(value_f, time_f));
            scale_f = GenBitsF32((distance + ((gt_fpu_bits(value_f) >> 1) | 0x20000000U)) + 0x40000U);
            rate_f = GenMulF(GenSubF(value_f, time_f), delta_f);
            factor_f = GenMulF(rate_f, rate_f);
            ratio_f = GenBitsF32(gt_fpu_bits(rate_f) & 0xfffff000U);
            delta_f = GenMulF(delta_f, GenSubF(GenSubF(GenSubF(value_f, time_f), GenMulF(ratio_f, scale_f)), GenMulF(ratio_f, GenSubF(value_f, GenSubF(scale_f, time_f)))));
            scale_f = GenAddF(GenMulF(GenMulF(factor_f, factor_f), GenAddF(GenMulF(factor_f, GenAddF(GenMulF(factor_f, GenAddF(GenMulF(factor_f, GenAddF(GenMulF(factor_f, GenAddF(GenMulF(factor_f, gen_fdata_004b2430), gen_fdata_004b2434)), gen_fdata_004b2438)), gen_fdata_004b2420)), gen_fdata_004b243c)), gen_fdata_004b2440)), GenMulF(delta_f, GenAddF(rate_f, ratio_f)));
            value_f = GenBitsF32(gt_fpu_bits(GenAddF(scale_f, GenAddF(GenMulF(ratio_f, ratio_f), gen_fdata_004b2444))) & 0xfffff000U);
            time_f = GenAddF(GenMulF(delta_f, value_f), GenMulF(rate_f, GenSubF(scale_f, GenSubF(GenSubF(value_f, gen_fdata_004b2444), GenMulF(ratio_f, ratio_f)))));
            scale_f = GenBitsF32(gt_fpu_bits(GenAddF(GenMulF(ratio_f, value_f), time_f)) & 0xfffff000U);
            ratio_f = GenAddF(GenAddF(GenMulF(scale_f, gen_fdata_004b244c), GenMulF(GenSubF(time_f, GenSubF(scale_f, GenMulF(ratio_f, value_f))), gen_fdata_004b2450)), gen_arru8_00492228[index]);
            value_f = GenBitsF32(gt_fpu_bits(GenAddF(gt_fpu_cvt_s_w(result), GenAddF(GenAddF(GenMulF(scale_f, gen_fdata_004b2448), ratio_f), gen_arru8_00492220[index]))) & 0xfffff000U);
            ratio_f = GenSubF(ratio_f, GenSubF(GenSubF(GenSubF(value_f, gt_fpu_cvt_s_w(result)), gen_arru8_00492220[index]), GenMulF(scale_f, gen_fdata_004b2448)));
          }
          else
          {
            if (gt_fpu_bits(ratio_f) < 0x3f7ffff8U)
            {
              if ((s32) gt_fpu_bits(fvalue2) < 0)
              {
                return gen_fdata_004b2410;
              }
              return 0.0f;
            }
            if (0x3f800007U < gt_fpu_bits(ratio_f))
            {
              if ((s32) gt_fpu_bits(fvalue2) < 1)
              {
                return 0.0f;
              }
              return gen_fdata_004b2410;
            }
            scale_f = GenSubF(scale_f, gen_fdata_004b240c);
            ratio_f = GenAddF(GenMulF(scale_f, gen_fdata_004b2418), GenMulF(GenMulF(GenMulF(scale_f, scale_f), GenSubF(gen_fdata_004b2424, GenMulF(scale_f, GenAddF(GenMulF(scale_f, gen_fdata_004b241c), gen_fdata_004b2420)))), gen_fdata_004b2428));
            value_f = GenBitsF32(gt_fpu_bits(GenAddF(GenMulF(scale_f, gen_fdata_004b2414), ratio_f)) & 0xfffff000U);
            ratio_f = GenSubF(ratio_f, GenSubF(value_f, GenMulF(scale_f, gen_fdata_004b2414)));
          }
          scale_f = gen_fdata_004b240c;
          if (((s32) gt_fpu_bits(fvalue) < 0) && (status == 1))
          {
            scale_f = gen_data_004b2454;
          }
          time_f = GenMulF(value_f, GenBitsF32(gt_fpu_bits(weight_f) & 0xfffff000U));
          ratio_f = GenAddF(GenMulF(value_f, GenSubF(weight_f, GenBitsF32(gt_fpu_bits(weight_f) & 0xfffff000U))), GenMulF(ratio_f, weight_f));
          weight_f = GenAddF(ratio_f, time_f);
          value_f = GenBitsF32(gt_fpu_bits(weight_f) & 0x7fffffffU);
          if ((s32) gt_fpu_bits(weight_f) < 1)
          {
            if ((0x43160000U < gt_fpu_bits(value_f)) || ((gt_fpu_bits(value_f) == 0x43160000U) && (ratio_f <= GenSubF(weight_f, time_f))))
            {
              return GenMulF(GenMulF(scale_f, gen_fdata_004b2460), gen_fdata_004b2460);
            }
          }
          else
            if ((0x43000000U < gt_fpu_bits(value_f)) || ((gt_fpu_bits(value_f) == 0x43000000U) && (GenSubF(weight_f, time_f) < GenAddF(ratio_f, gen_fdata_004b245c))))
          {
            return GenMulF(GenMulF(scale_f, gen_fdata_004b2458), gen_fdata_004b2458);
          }
          status = 0;
          delta = 0;
          delta_f = weight_f;
          if (0x3f000000U < gt_fpu_bits(value_f))
          {
            state = gt_fpu_bits(weight_f) + (0x800000U >> (((((s32) gt_fpu_bits(value_f)) >> 0x17) - 0x7e) & 0x1f));
            offset = ((state & 0x7fffffffU) >> 0x17) - 0x7f;
            time_f = GenSubF(time_f, GenBitsF32(state & (~(0x7fffffU >> (offset & 0x1f)))));
            status = ((s32) ((state & 0x7fffffU) | 0x800000U)) >> ((0x17 - offset) & 0x1f);
            delta_f = GenAddF(ratio_f, time_f);
            if ((s32) gt_fpu_bits(weight_f) < 0)
            {
              status = -status;
            }
            delta = (s32) ((u32) status << 0x17);
          }
          delta_f = GenBitsF32(gt_fpu_bits(delta_f) & 0xfffff000U);
          weight_f = GenAddF(GenMulF(GenSubF(ratio_f, GenSubF(delta_f, time_f)), gen_fdata_004b2468), GenMulF(delta_f, gen_fdata_004b246c));
          ratio_f = GenAddF(GenMulF(delta_f, gen_fdata_004b2464), weight_f);
          value_f = GenMulF(ratio_f, ratio_f);
          weight_f = GenSubF(weight_f, GenSubF(ratio_f, GenMulF(delta_f, gen_fdata_004b2464)));
          value_f = GenSubF(ratio_f, GenMulF(value_f, GenAddF(GenMulF(value_f, GenSubF(GenMulF(value_f, GenAddF(GenMulF(value_f, GenSubF(GenMulF(value_f, gen_fdata_004b2470), gen_fdata_004b2474)), gen_fdata_004b2478)), gen_fdata_004b247c)), gen_fdata_004b2480)));
          correction_f = GenSubF(gen_fdata_004b240c, GenSubF(GenSubF(GenDivF(GenMulF(ratio_f, value_f), GenSubF(value_f, gen_fdata_004b2484)), GenAddF(weight_f, GenMulF(ratio_f, weight_f))), ratio_f));
          result_bits = gt_fpu_bits(correction_f) + (u32) delta;
          value_f = GenBitsF32(result_bits);
          if (((s32) result_bits >> 0x17) < 1)
          {
            value_f = FUN_0036acc4(correction_f, status);
          }
          fvalue = GenMulF(value_f, scale_f);
        }
      }
    }
    else
    {
      fvalue = GenAddF(fvalue2, fvalue);
    }
  }
  else
  {
    fvalue = GenAddF(fvalue2, fvalue);
  }
  return fvalue;
}
