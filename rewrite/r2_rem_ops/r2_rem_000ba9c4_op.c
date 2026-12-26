/* GT PSP EBOOT 0x000ba9c4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000ba9c4_op(GenObj_rem_arg0_7e21ec *value, float *object2)
{
  s32 offset;
  GenObj_rem_000ba9c4_tmp2 *entry;
  u32 word;
  float *handle;
  u32 offset2;
  GenObj_rem_000ba9c4_tmp5 *entry2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  GenObj_rem_000ba9c4_tmp2 *result;
  s32 count;
  entry2 = GT_LOAD_P(GenObj_rem_000ba9c4_tmp5, value->f_18);
  offset = gen_callee_1f5660_000d1910(((void *) GT_LOAD_P(void, value->f_c_ptr)) + 4);
  result = gen_callee_43c90b_000db13c(value->f_c, value->f_10);
  count = result->f_18;
  if (entry2->f_98 == '\0')
  {
    word = 0;
  }
  else
  {
    word = 0;
    if (((0 < offset) && (0 < count)) && ((word = 0, count <= offset)))
    {
      if (object2 == 0)
      {
        word = 1;
      }
      else
      {
        fvalue = (float) GT_LOAD_FN(GenVfn_000ba9c4_1, GT_LOAD_P(GenVt_000ba9c4_obj1, ((GenObj_rem_000ba9c4_obj1 *) GT_LOAD_P(void, value->f_1c))->f_0)->f_14)(((GenObj_rem_000ba9c4_obj1 *) GT_LOAD_P(void, value->f_1c)));
        fvalue3 = GenMulF(fvalue, gt_fpu_cvt_s_w(offset));
        handle = gen_callee_6e8e86_000db13c(value->f_c, value->f_10);
        fvalue2 = 0.0f;
        if (0.0f < fvalue3)
        {
          fvalue2 = GenDivF(GenAddF(GenMulF(fvalue, (float) (count - 1)), *handle), fvalue3);
        }
        entry = GT_LOAD_P(GenObj_rem_000ba9c4_tmp2, value->f_14);
        fvalue = (float) gen_callee_98b763_001428c0(fvalue2, ((void *) entry) + 0x27c);
        offset = gen_callee_3bbdf4_000d61c8(value->f_c, value->f_10);
        if (1 < (offset + 1))
        {
          fvalue = GenMulF(fvalue, GenDivF(entry->f_288, (float) (offset + 1)));
        }
        offset2 = (u32) entry2->f_99;
        if (offset2 != 0)
        {
          fvalue2 = (float) gen_callee_98b763_001428c0(GenDivF(gt_fpu_cvt_s_w((s32) (offset2 - 1)), 100.0f), ((void *) entry) + 0x2b0);
          fvalue = GenMulF(fvalue, fvalue2);
        }
        word = 1;
        *object2 = fvalue;
      }
    }
  }
  return word;
}
