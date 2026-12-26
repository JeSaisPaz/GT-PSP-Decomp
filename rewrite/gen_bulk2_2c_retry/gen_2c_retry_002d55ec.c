/* GT PSP EBOOT 0x002d55ec - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d55ec(float fvalue)
{
  float fvalue2;
  fvalue2 = 0.0f;
  gen_callee_33f315_002e7908(GT_LOAD_P(void, gen_ptr_0053c5f8));
  if (fvalue < gen_fdata_004b2070)
  {
    if ((0.0f <= fvalue) && ((fvalue2 = fvalue, gen_fdata_004b2070 <= fvalue)))
    {
      fvalue2 = gen_fdata_004b2070;
    }
  }
  else
  {
    fvalue2 = gen_fdata_004b2070;
  }
  gen_callee_f48431_002da5a4(fvalue2);
  gen_callee_ae244b_002e23e0(fvalue2);
  gen_callee_504557_002e5250(fvalue2);
  gen_callee_cc35cf_002e74cc(fvalue2);
  gen_callee_d6845b_002da8c4(fvalue2);
  gen_callee_2c220f_002e7930(GT_LOAD_P(void, gen_ptr_0053c5f8));
  return;
}
