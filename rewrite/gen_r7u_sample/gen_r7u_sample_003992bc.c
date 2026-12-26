/* GT PSP EBOOT 0x003992bc - leaf helper */
#include "gen_r7u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u8 *gen_r7u_sample_003992bc(void)
{
  s32 state;
  if ((gen_u8_00571620 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571620), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571968 , gen_arru8_00485848);
    gen_data_00571964 = 0;
    gen_data_0057196c = 0;
    gen_data_00571974 = 0;
    gen_data_00571984 = 0;
    gen_data_00571970 = 0;
    gen_data_00571980 = 0;
    gen_data_0057197c = 0;
    gen_data_0057198c = 0;
    GT_STORE_P(gen_ptr_00571960 , gen_tbl_004bcd08);
    gen_data_00571990 = 0;
    gen_callee_00360494(gen_arru8_00571620);
  }
  return gen_arru8_00571960;
}
