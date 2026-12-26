/* GT PSP EBOOT 0x001ac044 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001ac044(GenObj_c2r3_sample_arg0_5c486c *value, void *value2)
{
  gen_callee_003304e0(gen_arru8_004f0acc);
  if (value2 != 0)
  {
    gen_callee_00257a08(value2);
  }
  if (GT_LOAD_P(s32, value->f_40) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(s32, value->f_40));
  }
  GT_STORE_P(value->f_40 , value2);
  gen_callee_001abe84(value, value2);
  gen_callee_0033057c(gen_arru8_004f0acc);
  return;
}
