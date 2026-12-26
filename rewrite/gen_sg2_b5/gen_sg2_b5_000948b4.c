/* GT PSP EBOOT 0x000948b4 - leaf helper */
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

s32 gen_sg2_b5_000948b4(GenObj_sg2_b5_arg0_6156ad *value, s32 value2, u32 value3)
{
  u32 result;
  s32 offset;
  result = gen_callee_baf428_000f5420(value, value2 + 0x10);
  GT_LOAD_FN(GenVfn_000948b4_1, GT_LOAD_P(GenVt_000948b4_obj1, ((GenObj_sg2_b5_000948b4_obj1 *) GT_LOAD_P(void, value->f_40))->f_0)->f_44)(GT_LOAD_P(void, value->f_40), result);
  offset = gen_callee_96108b_00094874(value3);
  return value2 + offset;
}
