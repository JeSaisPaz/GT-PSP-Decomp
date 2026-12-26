/* GT PSP EBOOT 0x000bee20 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000bee20_op(GenObj_rem_arg0_397973 *value)
{
  GenFrame_000bee20 frame;
  GenObj_rem_000bee20_tmp *entry;
  float *handle;
  s32 word;
  u32 result;
  GenObj_rem_000bee20_ptr *entry2;
  GenObj_rem_000bee20_tmp4 *entry3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  entry3 = GT_LOAD_P(GenObj_rem_000bee20_tmp4, value->f_24);
  if (entry3->f_10 != '\x03')
  {
    if (entry3->f_10 == '\x04')
    {
      return;
    }
    entry = GT_LOAD_P(GenObj_rem_000bee20_tmp, value->f_8);
    entry2 = GT_LOAD_P(GenObj_rem_000bee20_ptr, value->f_1c);
    if ((entry->f_3 != '\x02') && (entry->f_e == '\0'))
    {
      return;
    }
    if ((entry3->f_97 & 0x10) == 0)
    {
      return;
    }
    if (((u8) entry->f_69e) == '\0')
    {
      return;
    }
    entry3 = (void *) GT_LOAD_FN(GenVfn_000bee20_1, GT_LOAD_P(GenVt_000bee20_ptr, entry2->f_0)->f_18)(entry2, 3);
    if (entry3 == 0)
    {
      return;
    }
    result = GT_LOAD_FN(GenVfn_000bee20_2, GT_LOAD_P(GenVt_000bee20_ptr, entry2->f_0)->f_24)(entry2, 3);
    gen_callee_4d63a1_000bb94c(result, value);
    return;
  }
  entry2 = GT_LOAD_P(GenObj_rem_000bee20_ptr, value->f_1c);
  entry = (void *) GT_LOAD_FN(GenVfn_000bee20_1, GT_LOAD_P(GenVt_000bee20_ptr, entry2->f_0)->f_18)(entry2, 4);
  if ((entry == 0) || ((gen_callee_e4728c_000c10b8(frame.f_3c, entry2, 4), frame.f_3c[0] < 6)))
  {
    gen_callee_284712_000bb978(6, 0, value);
    return;
  }
  if (GT_LOAD_P(GenObj_rem_000bee20_tmp, value->f_8)->f_3 == '\0')
  {
    entry = gen_callee_6e8e86_000db13c(value->f_c, value->f_10);
    (void) word;
    if (entry->f_25 == '\0')
    {
      GT_LOAD_FN(GenVfn_000bee20_3, GT_LOAD_P(GenVt_000bee20_ptr, entry2->f_0)->f_40)(entry2, &frame.f_40);
      entry = (void *) GT_LOAD_P(GenVt_000bee20_ptr, entry2->f_0);
      goto label_1;
    }
  }
  else
  {
    (void) word;
  }
  GT_LOAD_FN(GenVfn_000bee20_3, GT_LOAD_P(GenVt_000bee20_ptr, entry2->f_0)->f_44)(entry2, &frame.f_40);
  entry = (void *) GT_LOAD_P(GenVt_000bee20_ptr, entry2->f_0);
  label_1:
  fvalue = (float) GT_LOAD_FN(GenVfn_000bee20_4, GT_LOAD_P(GenVt_000bee20_ptr, entry2->f_0)->f_14)(entry2);

  fvalue3 = GenMulF(fvalue, 0.5f);
  if (GenAddF(fvalue, fvalue3) <= frame.f_40)
  {
    frame.f_40 = GenSubF(frame.f_40, fvalue);
    result = value->f_c;
  }
  else
  {
    result = value->f_c;
  }
  handle = gen_callee_b8ce75_000db13c(result, value->f_10);
  fvalue4 = *handle;
  entry = gen_callee_6e8e86_000db13c(value->f_c, value->f_10);
  fvalue2 = entry->f_4;
  if (fvalue4 < fvalue3)
  {
    fvalue4 = GenAddF(fvalue4, fvalue);
  }
  if (fvalue2 < fvalue3)
  {
    fvalue2 = GenAddF(fvalue2, fvalue);
  }
  if ((fvalue2 < frame.f_40) && (frame.f_40 <= fvalue4))
  {
    result = 6;
    if ((GT_LOAD_P(GenObj_rem_000bee20_tmp, value->f_8)->f_3 == '\0') && ((result = 7, entry3->f_a5 != '\0')))
    {
      result = 6;
    }
    gen_callee_284712_000bb978(result, 0, value);
  }
  return;
}
