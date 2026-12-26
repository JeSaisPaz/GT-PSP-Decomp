/* GT PSP EBOOT 0x0039a47c - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u8 *gen_38_b_nt_0039a47c(void)
{
  s32 state;
  if ((gen_u8_00571548 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571548), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571af0 , gen_arru8_00485848);
    gen_data_00571aec = 0;
    gen_data_00571af4 = 0;
    gen_data_00571afc = 0;
    gen_data_00571b0c = 0;
    gen_data_00571af8 = 0;
    gen_data_00571b08 = 0;
    gen_data_00571b04 = 0;
    gen_data_00571b14 = 0;
    GT_STORE_P(gen_ptr_00571ae8 , gen_tbl_004bc110);
    gen_data_00571b18 = 0;
    gen_callee_00360494(gen_arru8_00571548);
  }
  return gen_arru8_00571ae8;
}
