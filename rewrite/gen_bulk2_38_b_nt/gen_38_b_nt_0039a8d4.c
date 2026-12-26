/* GT PSP EBOOT 0x0039a8d4 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u8 *gen_38_b_nt_0039a8d4(void)
{
  s32 state;
  if ((gen_u8_005717b0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005717b0), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571b60 , gen_arru8_00485848);
    gen_data_00571b5c = 0;
    gen_data_00571b64 = 0;
    gen_data_00571b6c = 0;
    gen_data_00571b7c = 0;
    gen_data_00571b68 = 0;
    gen_data_00571b78 = 0;
    gen_data_00571b74 = 0;
    gen_data_00571b84 = 0;
    GT_STORE_P(gen_ptr_00571b58 , gen_tbl_004bbfe0);
    gen_data_00571b88 = 0;
    gen_callee_00360494(gen_arru8_005717b0);
  }
  return gen_arru8_00571b58;
}
