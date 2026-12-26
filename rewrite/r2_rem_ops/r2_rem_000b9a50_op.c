/* GT PSP EBOOT 0x000b9a50 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

float r2_rem_000b9a50_op(float fvalue, GenObj_rem_arg1_3ba716 *object2, u32 value3, u32 value4, GenObj_rem_arg4_f8534c *object5)
{
  GenFrame_000b9a50 frame;
  GenObj_rem_000b9a50_tmp *entry;
  void *handle;
  void *handle2;
  u32 idx;
  u32 next_idx;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  fvalue2 = (float) GT_LOAD_FN(GenVfn_000b9a50_1, GT_LOAD_P(GenVt_000b9a50_object2, object2->f_0)->f_14)(object2);
  fvalue3 = 0.0f;
  if (0.0f < fvalue2)
  {
    if (fvalue2 < fvalue)
    {
      do
      {
        fvalue = GenSubF(fvalue, fvalue2);
      }
      while (fvalue2 < fvalue);
    }
    else
    {
      for (; fvalue < 0.0f; fvalue = GenAddF(fvalue, fvalue2))
      {
      }

    }
    gen_callee_ed44f2_000c10b8(frame.f_40, object2, 6);
    idx = (u32) frame.f_40[0];
    if (0 < frame.f_40[0])
    {
      idx = 0;
      do
      {
        entry = gen_callee_b991ae_000c10c4(frame.f_40, (s32) idx);
        if (fvalue < entry->f_14)
          goto label_1;
        idx = idx + 1;
      }
      while (((u32) frame.f_40[0]) != idx);
      idx = (u32) frame.f_40[0];
    }
    label_1:
    idx = (idx + ((u32) frame.f_40[0])) - 1U;

    if (((s32) (((u32) frame.f_40[0]))) <= ((s32) idx))
    {
      for (idx = idx - ((u32) frame.f_40[0]); ((s32) (((u32) frame.f_40[0]))) <= ((s32) idx); idx = idx - ((u32) frame.f_40[0]))
      {
      }

    }
    next_idx = gen_callee_u_000c12a0(frame.f_40, idx);
    idx = next_idx + 1U;
    if (((s32) (((u32) frame.f_40[0]))) <= ((s32) idx))
    {
      idx = idx - ((u32) frame.f_40[0]);
    }
    handle = gen_callee_p_000c1324(frame.f_40, idx);
    fvalue4 = GenBitsF32((u32) GT_LOAD_P(GenObj_rem_GenObjNest_000b9a50_1, object5->f_0)->f_1360);
    handle2 = gen_callee_b991ae_000c10c4(frame.f_40, (s32) next_idx);
    fvalue3 = (float) gen_callee_ff0765_000b98f8(fvalue4, handle2, value3, object5, value4);
    handle = gen_callee_0f787b_000c10c4(frame.f_40, handle);
    fvalue2 = (float) gen_callee_ff0765_000b98f8(fvalue4, handle, value3, object5, value4);
    if (fvalue2 <= fvalue3)
    {
      fvalue3 = fvalue2;
    }
  }
  return fvalue3;
}
