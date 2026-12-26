/* GT PSP EBOOT 0x000c286c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

s32 r2_rem_000c286c_op(u32 value, GenObj_rem_arg1_e93152 *object2, GenObj_rem_arg2_3e5f25 *object3)
{
  GenFrame_000c286c frame;
  GenObj_rem_000c286c_tmp *handle;
  GenObj_rem_000c286c_tmp2 *entry;
  GenObj_rem_000c286c_tmp2 *entry2;
  u32 word;
  void *handle2;
  GenObj_rem_000c286c_tmp6 *entry3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  GenObj_rem_000c286c_tmp2 *result;
  s32 last_idx;
  s32 cur_idx;
  s32 nxt_idx;
  (void) value;
  if ((object3->f_0 & 2) != 0)
  {
    object3->f_20 = 0xffffffff;
    object3->f_24 = 0xffffffff;
    object3->f_18 = 0xffffffff;
    object3->f_1c = 0xffffffff;
  }
  fvalue = (float) GT_LOAD_FN(GenVfn_000c286c_1, GT_LOAD_P(GenVt_000c286c_object2, object2->f_0)->f_14)(object2, object2, object3);
  fvalue4 = GenAddF((float) object3->f_10, (float) object3->f_14);
  if (fvalue4 < 0.0f)
  {
    fvalue4 = GenAddF(fvalue4, fvalue);
  }
  else
    if (fvalue <= fvalue4)
  {
    fvalue4 = GenSubF(fvalue4, fvalue);
  }
  if (fvalue4 < GenMulF(fvalue, 0.5f))
  {
    fvalue4 = GenAddF(fvalue4, fvalue);
  }
  gen_callee_ed44f2_000c10b8(frame.f_38, object2, object3->f_8);
  result = (GenObj_rem_000c286c_tmp2 *) gen_callee_81e002_000c10c4(frame.f_38, 0);
  if (result->f_14 <= fvalue4)
  {
    last_idx = frame.f_38[0] - 1;
    result = (GenObj_rem_000c286c_tmp2 *) gen_callee_81e002_000c10c4(frame.f_38, last_idx);
    if (result->f_14 <= fvalue4)
    {
      return -1;
    }
    result = 0;
    nxt_idx = 0;
    if (last_idx < 1)
    {
      fvalue = 0.0f;
      cur_idx = 0;
    }
    else
    {
      cur_idx = 0;
      while (1)
      {
        entry = (GenObj_rem_000c286c_tmp2 *) gen_callee_81e002_000c10c4(frame.f_38, cur_idx);
        nxt_idx = cur_idx + 1;
        entry2 = (GenObj_rem_000c286c_tmp2 *) gen_callee_81e002_000c10c4(frame.f_38, nxt_idx);
        fvalue = entry->f_14;
        if ((fvalue <= fvalue4) && (fvalue4 < entry2->f_14))
        {
          fvalue = GenDivF(GenSubF(fvalue4, fvalue), GenSubF(entry2->f_14, fvalue));
          goto label_1;
        }
        if (last_idx == nxt_idx)
          break;
        cur_idx = nxt_idx;
      }

      fvalue = 0.0f;
    }
    label_1:
    entry3 = (GenObj_rem_000c286c_tmp6 *) gen_callee_81e002_000c10c4(frame.f_38, cur_idx);

    result = (GenObj_rem_000c286c_tmp2 *) gen_callee_81e002_000c10c4(frame.f_38, nxt_idx);
    word = object3->f_0;
    if ((word & 1) != 0)
    {
      fvalue3 = entry3->f_4;
      fvalue4 = result->f_4;
      object3->f_2c = GenAddF(entry3->f_8, GenMulF(fvalue, GenSubF(result->f_8, entry3->f_8)));
      object3->f_28 = GenAddF(fvalue3, GenMulF(fvalue, GenSubF(fvalue4, fvalue3)));
      object3->f_30 = GenAddF(entry3->f_c, GenMulF(fvalue, GenSubF(result->f_c, entry3->f_c)));
    }
    if ((word & 4) != 0)
    {
      fvalue2 = gen_callee_4ddb84_00346430(GenNegF(GenSubF(result->f_4, entry3->f_4)), GenSubF(result->f_8, entry3->f_8));
      gen_callee_a69af7_003458ac(fvalue2, &frame.f_40, &frame.f_3c);
      word = object3->f_0;
      object3->f_38 = GenBitsF32((u32) frame.f_3c);
      object3->f_34 = GenNegF(frame.f_40);
      object3->f_3c = 0;
    }
    if ((word & 2) == 0)
    {
      return cur_idx;
    }
    word = entry3->f_3c;
    object3->f_18 = entry3->f_38;
    object3->f_1c = word;
    word = result->f_3c;
    object3->f_20 = result->f_38;
    object3->f_24 = word;
  }
  else
  {
    cur_idx = -1;
  }
  return cur_idx;
}
