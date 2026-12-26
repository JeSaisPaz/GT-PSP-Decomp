/* GT PSP EBOOT 0x00399db0 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u8 *gen_38_b_nt_00399db0(void)
{
  s32 state;
  if ((gen_u8_005717a8 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005717a8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571a80 , gen_arru8_00485848);
    gen_data_00571a7c = 0;
    gen_data_00571a84 = 0;
    gen_data_00571a8c = 0;
    gen_data_00571a9c = 0;
    gen_data_00571a88 = 0;
    gen_data_00571a98 = 0;
    gen_data_00571a94 = 0;
    gen_data_00571aa4 = 0;
    GT_STORE_P(gen_ptr_00571a78 , gen_tbl_004bc290);
    gen_data_00571aa8 = 0;
    gen_callee_00360494(gen_arru8_005717a8);
  }
  return gen_arru8_00571a78;
}
