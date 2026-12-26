/* GT PSP EBOOT 0x0039a6a8 - leaf helper */
#include "gen_r7u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u8 *gen_r7u_sample_0039a6a8(void)
{
  s32 state;
  if ((gen_u8_00571550 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571550), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571b28 , gen_arru8_00485848);
    gen_data_00571b24 = 0;
    gen_data_00571b2c = 0;
    gen_data_00571b34 = 0;
    gen_data_00571b44 = 0;
    gen_data_00571b30 = 0;
    gen_data_00571b40 = 0;
    gen_data_00571b3c = 0;
    gen_data_00571b4c = 0;
    GT_STORE_P(gen_ptr_00571b20 , gen_tbl_004bc028);
    gen_data_00571b50 = 0;
    gen_callee_00360494(gen_arru8_00571550);
  }
  return gen_arru8_00571b20;
}
