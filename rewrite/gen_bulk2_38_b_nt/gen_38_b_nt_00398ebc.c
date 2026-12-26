/* GT PSP EBOOT 0x00398ebc - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u8 *gen_38_b_nt_00398ebc(void)
{
  s32 state;
  if ((gen_u8_005717a0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005717a0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005718fc , gen_arru8_00485848);
    gen_data_005718f8 = 0;
    gen_data_00571900 = 0;
    gen_data_00571908 = 0;
    gen_data_00571918 = 0;
    gen_data_00571904 = 0;
    gen_data_00571914 = 0;
    gen_data_00571910 = 0;
    gen_data_00571920 = 0;
    GT_STORE_P(gen_ptr_005718f4 , gen_tbl_004bce88);
    gen_data_00571924 = 0;
    gen_callee_00360494(gen_arru8_005717a0);
  }
  return gen_arru8_005718f4;
}
