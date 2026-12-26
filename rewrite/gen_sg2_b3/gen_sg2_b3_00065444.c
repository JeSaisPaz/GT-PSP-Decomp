/* GT PSP EBOOT 0x00065444 - leaf helper */
#include "gen_sg2_b3.h"
#include "../include/gt_fpu.h"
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

void gen_sg2_b3_00065444(float value_float, GenObj_sg2_b3_arg1_74d2e4 *value2)
{
  gen_callee_0a9b23_002ee640(((void *) value2) + 0x1a0);
  GT_STORE_P(value2->f_c4_ptr2 , ((void *) value2) + 0x1a0);
  gen_callee_456e3c_00066280(value_float, ((void *) value2) + 0x1b0);
  gen_callee_1d1a8e_00076c3c(value_float, ((void *) value2) + 0x74, 0);
  gen_callee_34eca2_003006b8(((void *) value2) + 0x80, value_float);
  GT_LOAD_FN(GenVfn_00065444_1, GT_LOAD_P(GenVt_00065444_obj1, ((GenObj_sg2_b3_00065444_obj1 *) GT_LOAD_P(void, value2->f_1bc))->f_0)->f_30)(GT_LOAD_P(void, value2->f_1bc), 0);
  GT_LOAD_FN(GenVfn_00065444_2, GT_LOAD_P(GenVt_00065444_obj1, ((GenObj_sg2_b3_00065444_obj1 *) GT_LOAD_P(void, value2->f_1bc))->f_0)->f_20)(value_float, (void *) GT_LOAD_P(void, value2->f_1bc));
  gen_callee_a875ed_003304e0(value2);
  GT_LOAD_FN(GenVfn_00065444_3, GT_LOAD_P(GenVt_00065444_obj1, ((GenObj_sg2_b3_00065444_obj1 *) GT_LOAD_P(void, value2->f_1bc))->f_0)->f_14)(((GenObj_sg2_b3_00065444_obj1 *) GT_LOAD_P(void, value2->f_1bc)));
  gen_callee_bdf83c_0033057c(value2);
  GT_LOAD_FN(GenVfn_00065444_1, GT_LOAD_P(GenVt_00065444_obj1, ((GenObj_sg2_b3_00065444_obj1 *) GT_LOAD_P(void, value2->f_1bc))->f_0)->f_30)(GT_LOAD_P(void, value2->f_1bc), 0);
  gen_callee_22e2a3_000ac520(((void *) value2) + 0x28);
  return;
}
