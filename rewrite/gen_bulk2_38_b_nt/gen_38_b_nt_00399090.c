/* GT PSP EBOOT 0x00399090 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u8 *gen_38_b_nt_00399090(void)
{
  s32 state;
  if ((gen_u8_005714b8 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005714b8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571930 , gen_arru8_00485848);
    gen_data_0057192c = 0;
    gen_data_00571934 = 0;
    gen_data_0057193c = 0;
    gen_data_0057194c = 0;
    gen_data_00571938 = 0;
    gen_data_00571948 = 0;
    gen_data_00571944 = 0;
    gen_data_00571954 = 0;
    GT_STORE_P(gen_ptr_00571928 , gen_tbl_004bcdc8);
    gen_data_00571958 = 0;
    gen_callee_00360494(gen_arru8_005714b8);
  }
  return gen_arru8_00571928;
}
