/* GT PSP EBOOT 0x0032a98c - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_0032a98c(void)
{
  GenFrame_0032a98c frame;
  u32 result;
  if (gen_data_005650f8 == 0)
  {
    gen_u8_005650f4 = 1;
    GT_STORE_P(frame.f_20 , (void *) gen_func_0032aac8);
    frame.f_1c = 0;
    result = gen_callee_0032a314(3, 0);
    result = gen_callee_0032a134(result);
    gen_data_005650f8 = gen_callee_0031796c(&frame.f_20, result, 0);
  }
  return;
}
