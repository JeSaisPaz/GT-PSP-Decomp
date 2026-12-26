/* GT PSP EBOOT 0x00065254 - leaf helper */
#include "gen_sg2_b3.h"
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

void fn_str_update_variable_00065254(GenObj_sg2_b3_arg0_3a6c32 *value)
{
  u32 result;
  u32 result2;
  result = gen_callee_11f4c2_002bb3cc(gen_str_0049b618, 0x100);
  value->f_1bc = result;
  result2 = gen_callee_11f4c2_002bb3cc(gen_str_0049b628, 0x100);
  value->f_1c0 = result2;
  GT_LOAD_FN(GenVfn_00065254_1, GT_LOAD_P(GenVt_00065254_obj1, ((GenObj_sg2_b3_00065254_obj1 *) GT_LOAD_P(void, value->f_1bc_ptr))->f_0)->f_c)(GT_LOAD_P(void, value->f_1bc_ptr));
  GT_LOAD_FN(GenVfn_00065254_3, GT_LOAD_P(GenVt_00065254_obj2, ((GenObj_sg2_b3_00065254_obj2 *) GT_LOAD_P(void, value->f_1c0_ptr))->f_0)->f_c)(((GenObj_sg2_b3_00065254_obj2 *) GT_LOAD_P(void, value->f_1c0_ptr)));
  GT_LOAD_FN(GenVfn_00065254_2, GT_LOAD_P(GenVt_00065254_obj1, ((GenObj_sg2_b3_00065254_obj1 *) GT_LOAD_P(void, value->f_1bc_ptr))->f_0)->f_30)(GT_LOAD_P(void, value->f_1bc_ptr), 0);
  GT_LOAD_FN(GenVfn_00065254_2, GT_LOAD_P(GenVt_00065254_obj2, ((GenObj_sg2_b3_00065254_obj2 *) GT_LOAD_P(void, value->f_1c0_ptr))->f_0)->f_30)(GT_LOAD_P(void, value->f_1c0_ptr), 0);
  return;
}
