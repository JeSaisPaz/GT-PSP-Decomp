/* GT PSP EBOOT 0x00399b84 - leaf helper */
#include "gen_r7u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u8 *gen_r7u_sample_00399b84(void)
{
  s32 state;
  if ((gen_u8_00571540 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571540), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571a48 , gen_arru8_00485848);
    gen_data_00571a44 = 0;
    gen_data_00571a4c = 0;
    gen_data_00571a54 = 0;
    gen_data_00571a64 = 0;
    gen_data_00571a50 = 0;
    gen_data_00571a60 = 0;
    gen_data_00571a5c = 0;
    gen_data_00571a6c = 0;
    GT_STORE_P(gen_ptr_00571a40 , gen_tbl_004bc2d8);
    gen_data_00571a70 = 0;
    gen_callee_00360494(gen_arru8_00571540);
  }
  return gen_arru8_00571a40;
}
