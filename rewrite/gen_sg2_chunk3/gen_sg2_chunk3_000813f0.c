/* GT PSP EBOOT 0x000813f0 - leaf helper */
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

void gen_sg2_chunk3_000813f0(GenObj_sg2_chunk3_arg0_d7cfd8 *value, s32 value2)
{
  u32 *handle;
  value->f_18c = 0;
  value->f_40 = value2;
  if (value2 == 0)
  {
    return;
  }
  handle = gen_callee_099a3a_003a2000(value2, gen_code_00080ee8);
  GT_STORE_P(value->f_44_ptr2 , (void *) handle);
  gen_callee_0abd87_002f53dc(*handle, handle, gen_tbl_00485a00, 2);
  GT_STORE_P(GT_LOAD_P(GenObj_sg2_chunk3_GenObjNest_000813f0_1, value->f_44)->f_4_ptr2 , ((void *) value) + 0x50);
  gen_callee_374157_002f4ff0(GT_LOAD_P(GenObj_sg2_chunk3_GenObjNest_000813f0_1, value->f_44), (value->f_78 << 0x14) >> 0x14);
  value->f_16c = 0;
  gen_callee_8a840e_00080da0(value, 1);
  gen_callee_ec13f9_0008131c(value);
  gen_callee_7ace7c_00080ef8(value);
  return;
}
