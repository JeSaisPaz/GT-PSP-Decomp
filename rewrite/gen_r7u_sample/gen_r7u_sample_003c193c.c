/* GT PSP EBOOT 0x003c193c - leaf helper */
#include "gen_r7u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u8 *gen_r7u_sample_003c193c(void)
{
  s32 state;
  if ((gen_u8_00572208 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00572208), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572758 , gen_arru8_0048647c);
    gen_data_00572754 = 0;
    gen_data_0057275c = 0;
    gen_data_00572764 = 0;
    gen_data_00572774 = 0;
    gen_data_00572760 = 0;
    gen_data_00572770 = 0;
    gen_data_0057276c = 0;
    gen_data_0057277c = 0;
    GT_STORE_P(gen_ptr_00572750 , gen_tbl_004c0940);
    gen_data_00572780 = 0;
    gen_callee_00360494(gen_arru8_00572208);
  }
  return gen_arru8_00572750;
}
