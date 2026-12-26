/* GT PSP EBOOT 0x0039a208 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u8 *gen_38_b_nt_0039a208(void)
{
  s32 state;
  if ((gen_u8_005714d0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005714d0), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571ab4 , gen_arru8_00485848);
    gen_data_00571ab0 = 0;
    gen_data_00571ab8 = 0;
    gen_data_00571ac0 = 0;
    gen_data_00571ad0 = 0;
    gen_data_00571abc = 0;
    gen_data_00571acc = 0;
    gen_data_00571ac8 = 0;
    gen_data_00571ad8 = 0;
    GT_STORE_P(gen_ptr_00571aac , gen_tbl_004bc1d0);
    gen_data_00571adc = 0;
    gen_callee_00360494(gen_arru8_005714d0);
  }
  return gen_arru8_00571aac;
}
