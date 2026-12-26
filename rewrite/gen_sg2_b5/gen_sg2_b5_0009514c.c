/* GT PSP EBOOT 0x0009514c - leaf helper */
#include "gen_sg2_b5.h"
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

u32 gen_sg2_b5_0009514c(GenObj_sg2_b5_arg0_48263d *value, u32 value2, GenObj_sg2_b5_arg2_c76783 *object3, GenObj_sg2_b5_arg3_0e669a *object4, float *object5, float fvalue6)
{
  GenFrame_0009514c frame;
  u8 word;
  s32 state;
  GenObj_sg2_b5_0009514c_ptr *entry;
  GenObj_sg2_b5_0009514c_ptr2 *entry2;
  float fvalue;
  float fvalue2;
  u32 result;
  float fvalue3;
  float fvalue4;
  (void) value2;
  entry = GT_LOAD_P(GenObj_sg2_b5_0009514c_ptr, value->f_c);
  entry2 = GT_LOAD_P(GenObj_sg2_b5_0009514c_ptr2, entry->f_38);
  result = 0;
  if (entry2 != 0)
  {
    frame.f_84 = GenAddF(object3->f_8, 0.5f);
    frame.f_80 = GenNegF(object3->f_4);
    frame.f_88 = object3->f_0;
    frame.f_90 = 0xffffffff;
    frame.f_8c = 0xffffffff;
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_0009514c_1, GT_LOAD_P(GenVt_0009514c_ptr2, entry2->f_0)->f_8)(entry2, &frame.f_90, 0, object4, object5, fvalue6));
    entry = GT_LOAD_P(GenObj_sg2_b5_0009514c_ptr, value->f_c);
  }
  entry = (void *) GT_LOAD_FN(GenVfn_0009514c_2, GT_LOAD_P(GenVt_0009514c_ptr, entry->f_0)->f_2c)(entry);
  if (entry == 0)
  {
    return 0;
  }
  entry2 = (void *) GT_LOAD_FN(GenVfn_0009514c_3, GT_LOAD_P(GenVt_0009514c_ptr, entry->f_0)->f_1c)(entry);
  state = GT_LOAD_FN(GenVfn_0009514c_4, GT_LOAD_P(GenVt_0009514c_ptr, entry->f_0)->f_18)(entry, 5);
  if (state == 0)
  {
    return 0;
  }
  frame.f_68 = object3->f_0;
  frame.f_64 = object3->f_4;
  frame.f_60 = object3->f_8;
  frame.f_90 = 0x55;
  frame.f_88 = 7.00649e-45f;
  frame.f_8c = 0;
  frame.f_84 = 0.0f;
  frame.f_7c = 0;
  frame.f_80 = gt_fpu_from_bits(result);
  GT_LOAD_FN(GenVfn_0009514c_1, GT_LOAD_P(GenVt_0009514c_ptr2, entry2->f_0)->f_8)(entry2, entry, &frame.f_90, 0, 0, 0.0f);
  if (object4 == 0)
  {
    return 0;
  }
  if (object5 == 0)
  {
    return 0;
  }
  if (GT_LOAD_P(GenObj_sg2_b5_GenObjNest_0009514c_1, frame.f_44) == 0)
  {
    return 0;
  }
  object4->f_4 = frame.f_58;
  object4->f_0 = frame.f_5c;
  fvalue4 = 0.0f;
  if ((*(u8 *) (void *) &GT_LOAD_P(GenObj_sg2_b5_GenObjNest_0009514c_1, frame.f_44)->f_0) != '\0')
  {
    fvalue4 = GT_LOAD_P(GenObj_sg2_b5_GenObjNest_0009514c_1, frame.f_44)->f_18;
    fvalue2 = GenSubF(frame.f_68, object3->f_0);
    fvalue3 = GenSubF(frame.f_64, object3->f_4);
    fvalue = (float) gen_callee_077832_00345d7c(GenAddF(GenMulF(fvalue2, fvalue2), GenMulF(fvalue3, fvalue3)));
    if (0.0f < fvalue)
    {
      if (GenSubF(GenMulF(fvalue2, object4->f_4), GenMulF(fvalue3, object4->f_0)) <= 0.0f)
      {
        if (fvalue4 < 0.0f)
        {
          word = GenNegF(fvalue) < fvalue4;
          fvalue4 = GenAddF(fvalue4, fvalue);
          if (word)
          {
            return 0;
          }
        }
        else
        {
          fvalue4 = GenAddF(fvalue4, fvalue);
        }
      }
      else
        if (fvalue4 <= 0.0f)
      {
        fvalue4 = GenSubF(fvalue4, fvalue);
      }
      else
      {
        word = fvalue4 < fvalue;
        fvalue4 = GenSubF(fvalue4, fvalue);
        if (word)
        {
          return 0;
        }
      }
    }
  }
  *object5 = fvalue4;
  return 1;
}
