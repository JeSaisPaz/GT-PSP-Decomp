/* GT PSP EBOOT 0x00399958 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u8 *gen_38_b_nt_00399958(void)
{
  s32 state;
  if ((gen_u8_00571500 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571500), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571a10 , gen_arru8_00485848);
    gen_data_00571a0c = 0;
    gen_data_00571a14 = 0;
    gen_data_00571a1c = 0;
    gen_data_00571a2c = 0;
    gen_data_00571a18 = 0;
    gen_data_00571a28 = 0;
    gen_data_00571a24 = 0;
    gen_data_00571a34 = 0;
    GT_STORE_P(gen_ptr_00571a08 , gen_tbl_004bc5c8);
    gen_data_00571a38 = 0;
    gen_callee_00360494(gen_arru8_00571500);
  }
  return gen_arru8_00571a08;
}
