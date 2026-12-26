/* GT PSP EBOOT 0x0007df18 - leaf helper */
#include "gen_sg2_chunk3.h"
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

void gen_sg2_chunk3_0007df18(GenObj_sg2_chunk3_arg0_b3c0f7 *value, GenObj_sg2_chunk3_arg1_e2138d *object2)
{
  GenObj_sg2_chunk3_0007df18_tmp *handle;
  void *handle2;
  GenObj_sg2_chunk3_0007df18_tmp *state;
  state = (GenObj_sg2_chunk3_0007df18_tmp *) gen_callee_5b4e82_0007d9d0(value->f_c, value->f_8);
  if ((((state == 0) || (((u8) GT_LOAD_P(GenObj_sg2_chunk3_GenObjNest_0007df18_1, value->f_4)->f_20) == '\0')) || ((state = (GenObj_sg2_chunk3_0007df18_tmp *) gen_callee_6fce6e_000669a0(GT_LOAD_P(GenObj_sg2_chunk3_GenObjNest_0007df18_1, value->f_4), 3), state == 0))) || (((-1) < (state->f_10 << 0x1c)) || ((handle2 = (void *) GT_LOAD_FN(GenVfn_0007df18_1, GT_LOAD_P(GenVt_0007df18_object2, object2->f_0)->f_24)(object2), handle2 == 0))))
  {
    return;
  }
  gen_callee_7beeed_0007de10(value->f_c, handle2, (state->f_10_u32 & 7) >> 2);
  return;
}
