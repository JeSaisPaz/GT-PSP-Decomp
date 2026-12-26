/* GT PSP EBOOT 0x00397cb8 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u8 *gen_38_b_nt_00397cb8(void)
{
  s32 state;
  if ((gen_u8_00571440 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571440), state != 0)))
  {
    GT_STORE_P(gen_ptr_0057188c , gen_arru8_00485848);
    gen_data_00571888 = 0;
    gen_data_00571890 = 0;
    gen_data_00571898 = 0;
    gen_data_005718a8 = 0;
    gen_data_00571894 = 0;
    gen_data_005718a4 = 0;
    gen_data_005718a0 = 0;
    gen_data_005718b0 = 0;
    GT_STORE_P(gen_ptr_00571884 , gen_tbl_004bbf28);
    gen_data_005718b4 = 0;
    gen_callee_00360494(gen_arru8_00571440);
  }
  return gen_arru8_00571884;
}
