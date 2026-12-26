/* GT PSP EBOOT 0x00009478 - leaf helper */
#include "gen_sg2_b1.h"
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

void gen_sg2_b1_00009478(GenObj_sg2_b1_arg0_e0cf20 *value, u32 value2)
{
  u32 result;
  s32 state;
  gen_callee_0b55d3_001670e4(value, value2);
  result = gen_callee_fa445b_001b94dc(value);
  state = gen_callee_be4eff_0035e344(0x210);
  gen_callee_e085da_00007f70(state, result);
  if (state != value->f_e8)
  {
    if (GT_LOAD_P(void, value->f_ec_ptr2) == 0)
    {
      value->f_e8 = state;
    }
    else
    {
      GT_LOAD_FN(GenVfn_00009478_1, GT_LOAD_P(GenVt_00009478_obj1, ((GenObj_sg2_b1_00009478_obj1 *) GT_LOAD_P(void, value->f_ec_ptr2))->f_0)->f_0)(((GenObj_sg2_b1_00009478_obj1 *) GT_LOAD_P(void, value->f_ec_ptr2)), value->f_e8_u32);
      value->f_ec = 0;
      value->f_e8_u32 = 0;
      value->f_e8 = state;
    }
    if ((gen_u8_005710f8 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_005710f8), state != 0)))
    {
      GT_STORE_P(gen_ptr_00571100 , gen_tbl_004b8d90);
      gen_callee_a3228d_00360494(gen_arru8_005710f8);
    }
    GT_STORE_P(value->f_ec_ptr3 , (void *) gen_arru8_00571100);
  }
  gen_callee_190b7f_000075e8(value->f_e8_u32, value2);
  return;
}
