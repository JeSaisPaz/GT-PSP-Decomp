/* GT PSP EBOOT 0x000671ac - leaf helper */
#include "gen_sg2_chunk2.h"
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

void gen_sg2_chunk2_000671ac(GenObj_sg2_chunk2_arg0_27d93b *value, u32 value2, u32 value3, u32 value4)
{
  GenFp_000671ac_ptr state;
  state = GT_LOAD_FN(GenFp_000671ac_ptr, GT_LOAD_P(GenVt_000671ac_obj1, ((GenObj_sg2_chunk2_000671ac_obj1 *) (&value->f_4))->f_0)->f_74);
  if (state == 0)
  {
    return;
  }
  (*state)(GT_LOAD_P(GenObj_sg2_chunk2_GenObjNest_000671ac_1, value->f_4)->f_78, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  return;
}
