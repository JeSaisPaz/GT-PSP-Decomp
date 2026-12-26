/* GT PSP EBOOT 0x000bd0b0 - leaf helper */
#include "r2_rem_ops.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000bd0b0_op(GenObj_rem_arg0_ef05fe *value, GenObj_rem_arg1_7e298e *object2)
{
  GenFrame_000bd0b0 frame;
  u32 state;
  GenObj_rem_000bd0b0_tmp2 *entry;
  float fvalue;
  float fvalue2;
  float fvalue3;
  entry = GT_LOAD_P(GenObj_rem_000bd0b0_tmp2, value->f_24);
  object2->f_c = 0.0f;
  object2->f_10 = 0.0f;
  frame.f_2c[0] = gen_callee_4ddb84_00346430(GenNegF(object2->f_0), object2->f_4);
  frame.f_30 = GT_LOAD_P(GenObj_rem_GenObjNest_000bd0b0_1, value->f_8)->f_704_u32;
  fvalue2 = (float) gen_callee_f0b7fc_0013860c(frame.f_2c, &frame.f_30);
  object2->f_8 = fvalue2;
  fvalue = GT_LOAD_P(GenObj_rem_GenObjNest_000bd0b0_1, value->f_8)->f_6c4;
  if (entry->f_f == '\x01')
  {
    fvalue3 = 0.17453292f;
    if (fvalue < 0.0f)
    {
      fvalue3 = 1.0471976f;
      if (fvalue <= (-8.333334f))
      {
        object2->f_c = GenBitsF32(0xffffffffu);
        goto label_1;
      }
      fvalue3 = GenSubF(0.17453292f, GenDivF(GenMulF(fvalue, 0.87266463f), 8.333334f));
    }
  }
  else
  {
    fvalue3 = 1.0471976f;
    if ((GenAbsF(fvalue2) < 1.0471976f) || (entry->f_f == '\x02'))
    {
      if ((-0.5555556f) < fvalue)
      {
        object2->f_c = 1.4013e-45f;
        if ((0.0f <= fvalue) || (GT_LOAD_P(GenObj_rem_GenObjNest_000bd0b0_1, value->f_8)->f_5f9 != '\0'))
        {
          fvalue3 = 1.0471976f;
        }
        else
        {
          object2->f_10 = 1.4013e-45f;
        }
      }
      else
      {
        object2->f_10 = 1.4013e-45f;
      }
      goto label_1;
    }
    if (0.5555556f < fvalue)
    {
      object2->f_10 = 1.4013e-45f;
      goto label_1;
    }
  }
  object2->f_c = GenBitsF32(0xffffffffu);
  label_1:
  if (((u8) entry->f_6c) == '\0')
  {
    state = gen_callee_d4ae86_000bcdcc(GenAbsF(fvalue2), fvalue3, value, 0, entry->f_97 & 1, entry->f_97 & 2);
    if (state != entry->f_f_u8)
    {
      entry->f_6c_u8 = 0xb4;
      entry->f_f = (s8) state;
    }
  }
  else
  {
    entry->f_6c = ((u8) entry->f_6c) + (-1);
  }

  return;
}
