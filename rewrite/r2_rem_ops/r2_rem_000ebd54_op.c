/* GT PSP EBOOT 0x000ebd54 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000ebd54_op(GenObj_rem_arg0_f17ead *value, s32 value2, u32 value3, s32 value4)
{
  u8 word;
  GenObj_rem_000ebd54_tmp *entry;
  GenObj_rem_000ebd54_tmp2 *entry2;
  GenObj_rem_000ebd54_ptr *entry3;
  u32 result;
  GenObj_rem_000ebd54_ptr2 *entry4;
  s32 state;
  s32 offset;
  float fvalue;
  float fvalue2;
  (void) value3;
  if ((((-1) < value4) && (value4 < value->f_d8)) && ((*((s8 *) (((void *) GT_LOAD_P(void, value->f_d4)) + value4))) != '\0'))
  {
    result = value->f_4;
    entry2 = gen_callee_6f54c3_000db13c(result, value4);
    state = entry2->f_14;
    entry2 = gen_callee_6f54c3_000db13c(result, value4);
    offset = entry2->f_18;
    entry2 = gen_callee_4e92b1_000d90e4(result, value4);
    if (entry2 != 0)
    {
      return;
    }
    if (value->f_24 != '\x01')
    {
      return;
    }
    entry2 = (void *) GT_LOAD_P(void, value->f_4_ptr);
    if (entry2 == 0)
    {
      return;
    }
    if (2 < (value2 - 3U))
    {
      return;
    }
    if ((*((s8 *) (((void *) GT_LOAD_P(void, value->f_d4)) + value4))) != (-1))
    {
      return;
    }
    entry3 = GT_LOAD_P(GenObj_rem_000ebd54_ptr, value->f_c);
    entry4 = GT_LOAD_P(GenObj_rem_000ebd54_ptr2, value->f_8);
    if (((entry3 == 0) || (entry4 == 0)) || ((entry = (void *) GT_LOAD_FN(GenVfn_000ebd54_1, GT_LOAD_P(GenVt_000ebd54_ptr, entry3->f_0)->f_5c)(entry3, 0), entry == 0)))
    {
      fvalue2 = 3.4028235e+38f;
    }
    else
    {
      fvalue2 = gt_fpu_cvt_s_w((s32) (((u32) entry->f_19) * (-10)));
      fvalue = (float) GT_LOAD_FN(GenVfn_000ebd54_2, GT_LOAD_P(GenVt_000ebd54_ptr2, entry4->f_0)->f_14)(entry4);
      if (fvalue < fvalue2)
      {
        fvalue2 = GenSubF(fvalue2, GenMulF(fvalue, gt_fpu_cvt_s_w((s32) GenDivF(fvalue2, fvalue))));
      }
      else
        if (fvalue2 < 0.0f)
      {
        fvalue2 = GenSubF(GenAddF(fvalue2, fvalue), GenMulF(fvalue, gt_fpu_cvt_s_w((s32) GenDivF(fvalue2, fvalue))));
      }
    }
    entry3 = GT_LOAD_P(GenObj_rem_000ebd54_ptr, value->f_cc);
    if (offset < state)
    {
      word = 0;
    }
    else
    {
      word = 1;
      if ((*((float *) (((void *) (((void *) GT_LOAD_P(void, entry3->f_0_ptr1)) + (value4 * 0x54))) + 0x14))) < fvalue2)
      {
        word = 0;
      }
    }
    if (0 < state)
    {
      offset = value4 << 3;
      if (!word)
        goto label_1;
      entry = (void *) GT_LOAD_P(void, entry3->f_8_ptr);
    }
    else
    {
      entry = (void *) GT_LOAD_P(void, entry3->f_8_ptr);
    }
    offset = value4 * 8;
    gen_callee_e33136_000ecf24(((void *) entry) + offset, entry2, value4, value2, 1);
    if (0 < state)
    {
      entry3 = GT_LOAD_P(GenObj_rem_000ebd54_ptr, value->f_cc);
      label_1:
      gen_callee_da46f6_000ecf24(offset + entry3->f_8, entry2, value4, value2, 0);

      return;
    }
  }
  return;
}
