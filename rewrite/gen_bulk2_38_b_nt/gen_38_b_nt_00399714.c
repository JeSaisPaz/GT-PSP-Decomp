/* GT PSP EBOOT 0x00399714 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u8 *gen_38_b_nt_00399714(void)
{
  s32 state;
  if ((gen_u8_005714e0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005714e0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005719d8 , gen_arru8_00485848);
    gen_data_005719d4 = 0;
    gen_data_005719dc = 0;
    gen_data_005719e4 = 0;
    gen_data_005719f4 = 0;
    gen_data_005719e0 = 0;
    gen_data_005719f0 = 0;
    gen_data_005719ec = 0;
    gen_data_005719fc = 0;
    GT_STORE_P(gen_ptr_005719d0 , gen_tbl_004bc7c8);
    gen_data_00571a00 = 0;
    gen_callee_00360494(gen_arru8_005714e0);
  }
  return gen_arru8_005719d0;
}
