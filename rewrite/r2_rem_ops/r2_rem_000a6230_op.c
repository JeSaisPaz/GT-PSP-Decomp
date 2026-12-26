/* GT PSP EBOOT 0x000a6230 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000a6230_op(float fvalue, GenObj_rem_arg1_9b275f *object2)
{
  GenFrame_000a6230 frame;
  u8 word;
  u8 word2;
  u8 word3;
  GenObj_rem_000a6230_tmp *entry;
  u32 result;
  u8 word4;
  GenObj_rem_000a6230_ptr *entry2;
  s32 *handle;
  float fvalue2;
  float fvalue3;
  if (GT_LOAD_P(GenObj_rem_000a6230_tmp, object2->f_c) == 0)
    goto label_1;
  GT_LOAD_FN(GenVfn_000a6230_1, GT_LOAD_P(GenVt_000a6230_object2, object2->f_0)->f_10)(object2, &frame.f_13c, fvalue);
  GT_LOAD_FN(GenVfn_000a6230_1, GT_LOAD_P(GenVt_000a6230_object2, object2->f_0)->f_14)(object2, ((void *) object2) + 0x190, 0.0f);
  gen_callee_00347114(frame.f_13c, frame.f_138, frame.f_134, ((void *) object2) + 0x190, ((void *) object2) + 0x150);
  gen_callee_00138320(GT_LOAD_P(GenObj_rem_000a6230_tmp, object2->f_c), ((void *) object2) + 0x1a0, ((void *) object2) + 0x1a4, ((void *) object2) + 0x1a8, ((void *) object2) + 428);
  if (((s8) object2->f_1b0) == '\0')
  {
    entry = GT_LOAD_P(GenObj_rem_000a6230_tmp, object2->f_c);
    label_2:
    gen_callee_00148a04(((void *) GT_LOAD_P(void, entry->f_c)) + 0x170, &frame.f_130, 0);

    object2->f_1bc = frame.f_128;
    object2->f_1b4 = frame.f_130;
    object2->f_1b8 = frame.f_12c;
    object2->f_1be = frame.f_126;
    object2->f_1b0_u8 = 1;
    entry = GT_LOAD_P(GenObj_rem_000a6230_tmp, object2->f_c);
  }
  else
  {
    if (((s8) object2->f_38) != '\0')
    {
      entry = GT_LOAD_P(GenObj_rem_000a6230_tmp, object2->f_c);
      goto label_2;
    }
    entry = GT_LOAD_P(GenObj_rem_000a6230_tmp, object2->f_c);
  }
  frame.f_140 = 0;
  fvalue2 = (float) gen_callee_0015311c(entry, &frame.f_140);
  word4 = 1;
  if (fvalue2 <= 0.1f)
  {
    word3 = 0;
    label_3:
    word4 = word3;

    word = 0;
  }
  else
  {
    word = 1;
    word3 = 1;
    if (((s8) object2->f_9c) != '\0')
      goto label_3;
  }
  object2->f_9c_u8 = word4;
  word2 = 0;
  if (word)
  {
    result = gen_callee_0031ad60(((void *) object2) + 160);
    fvalue3 = (float) gen_callee_0031aff8(result);
    word2 = 0;
    if (fvalue3 <= fvalue2)
    {
      word2 = 1;
    }
  }
  entry = 0;
  handle = ((void *) object2) + 160;
  entry2 = ((void *) object2) + 48;
  do
  {
    if (((s8) entry2->f_20) == '\0')
    {
      if (word2)
      {
        entry2->f_20_u8 = 1;
        result = gen_callee_0031ad60(handle);
        fvalue2 = (float) gen_callee_0031aff8(result);
        entry2->f_1c = (1.0f / ((fvalue2 * 0.1f) + 0.1f));
        result = gen_callee_0031ad60(handle);
        fvalue2 = (float) gen_callee_0031aff8(result);
        entry2->f_c = (((fvalue2 * 0.02f) + 0.01f) * (-(entry2->f_1c)));
        result = gen_callee_0031ad60(handle);
        fvalue2 = (float) gen_callee_0031aff8(result);
        entry2->f_14 = gt_fpu_bits((fvalue2 * 360.0f));
        result = gen_callee_0031ad60(handle);
        fvalue2 = (float) gen_callee_0031aff8(result);
        entry2->f_10 = gt_fpu_bits(((fvalue2 * 0.4f) + 0.8f));
      }
    }
    else
    {
      word4 = 1;
      fvalue2 = (entry2->f_c) + ((entry2->f_1c) * fvalue);
      if ((0.0f < (entry2->f_c)) || (fvalue2 <= 0.0f))
      {
        word4 = 0;
      }
      entry2->f_18 = word4;
      entry2->f_c = fvalue2;
      if (1.0f < fvalue2)
      {
        entry2->f_20_u8 = 0;
        entry2->f_c = 0;
      }
    }
    entry = ((void *) entry) + 1;
    entry2 = ((void *) entry2) + 24;
  }
  while (entry != ((void *) 4));
  label_1:
  object2->f_38_u8 = 0;

  return;
}
