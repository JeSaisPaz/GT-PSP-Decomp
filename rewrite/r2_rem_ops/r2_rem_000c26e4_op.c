/* GT PSP EBOOT 0x000c26e4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

float r2_rem_000c26e4_op(float fvalue, float fvalue2, float fvalue3, GenObj_rem_arg3_e55ec6 *object4, GenObj_rem_arg4_eb5e11 *value5, u32 value6)
{
  GenFrame_000c26e4 frame;
  GenObj_rem_000c26e4_ptr *entry;
  float fvalue4;
  if (value5->f_18 <= 500.0f)
  {
    if (value5->f_18 < (-500.0f))
    {
      return fvalue2;
    }
    gen_callee_2fa335_000c24ac(fvalue2, value5, value6, &frame.f_4c, 0);
    entry = (void *) GT_LOAD_FN(GenVfn_000c26e4_1, GT_LOAD_P(GenVt_000c26e4_object4, object4->f_0)->f_20)(object4);
    if (entry != 0)
    {
      frame.f_40 = value5->f_38;
      frame.f_30 = GenNegF(frame.f_48);
      frame.f_3c = value5->f_3c;
      frame.f_38 = frame.f_4c;
      frame.f_34 = frame.f_44;
      fvalue4 = (float) GT_LOAD_FN(GenVfn_000c26e4_3, GT_LOAD_P(GenVt_000c26e4_ptr, entry->f_0)->f_c)(fvalue, entry, &frame.f_38, frame.f_50, 0, gt_ptr_from_u32(*((u32 *) (((void *) value5) + 0x38))), gt_ptr_from_u32(*((u32 *) (((void *) value5) + 0x3c))));
      fvalue = GenSubF(fvalue, fvalue4);
      fvalue4 = (float) GT_LOAD_FN(GenVfn_000c26e4_2, GT_LOAD_P(GenVt_000c26e4_object4, object4->f_0)->f_14)(object4, gt_ptr_from_u32(*((u32 *) (((void *) object4) + 0x0))));
      if (GenMulF(fvalue4, 0.5f) < fvalue)
      {
        fvalue = GenSubF(fvalue, fvalue4);
      }
      else
        if (fvalue < GenMulF(fvalue4, -0.5f))
      {
        fvalue = GenAddF(fvalue, fvalue4);
      }
      fvalue2 = GenAddF(fvalue2, GenDivF(fvalue, fvalue3));
      if (1.0f < fvalue2)
      {
        fvalue2 = 1.0f;
      }
      else
        if (fvalue2 < 0.0f)
      {
        fvalue2 = 0.0f;
      }
    }
  }
  return fvalue2;
}
