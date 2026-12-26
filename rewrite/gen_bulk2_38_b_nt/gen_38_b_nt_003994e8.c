/* GT PSP EBOOT 0x003994e8 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u8 *gen_38_b_nt_003994e8(void)
{
  s32 state;
  if ((gen_u8_005714d8 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005714d8), state != 0)))
  {
    GT_STORE_P(gen_ptr_005719a0 , gen_arru8_00485848);
    gen_data_0057199c = 0;
    gen_data_005719a4 = 0;
    gen_data_005719ac = 0;
    gen_data_005719bc = 0;
    gen_data_005719a8 = 0;
    gen_data_005719b8 = 0;
    gen_data_005719b4 = 0;
    gen_data_005719c4 = 0;
    GT_STORE_P(gen_ptr_00571998 , gen_tbl_004bcbf8);
    gen_data_005719c8 = 0;
    gen_callee_00360494(gen_arru8_005714d8);
  }
  return gen_arru8_00571998;
}
