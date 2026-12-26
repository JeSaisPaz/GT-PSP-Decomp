/* GT PSP EBOOT 0x0005b22c - leaf helper */
#include "gen_sg2_c2.h"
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

u32 gen_sg2_c2_0005b22c(float fvalue, GenObj_sg2_c2_arg1_cfe187 *object2)
{
  GenObj_sg2_c2_0005b22c_tmp *entry;
  float fvalue2;
  fvalue2 = 0.0f;
  GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005b22c_1, object2->f_0)->f_4634 = fvalue;
  if ((0.0f <= fvalue) && ((fvalue2 = 4.0f, fvalue <= 1.0f)))
  {
    fvalue2 = GenMulF(fvalue, 4.0f);
  }
  entry = gen_callee_77a52a_0005b0b8(object2);
  entry->f_18 = GenAddF(fvalue2, 1.0f);
  return gt_u32_from_ptr(entry);
}
