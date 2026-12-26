/* GT PSP EBOOT 0x000908f4 - leaf helper */
#include "gen_sg2_b5.h"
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

s32 gen_sg2_b5_000908f4(GenObj_sg2_b5_arg0_42b845 *value, u32 value2, s32 value3, u32 value4, float fvalue5, u32 value6, u32 value7)
{
  s32 offset;
  (void) value2;
  GT_LOAD_FN(GenVfn_000908f4_1, GT_LOAD_P(GenVt_000908f4_obj1, ((GenObj_sg2_b5_000908f4_obj1 *) GT_LOAD_P(void, value->f_54))->f_0)->f_4c)(((GenObj_sg2_b5_000908f4_obj1 *) GT_LOAD_P(void, value->f_54)), gt_ptr_from_u32(value2), value3, value4, fvalue5, value6, value7);
  offset = gen_callee_3696bf_00094230();
  return value3 + offset;
}
