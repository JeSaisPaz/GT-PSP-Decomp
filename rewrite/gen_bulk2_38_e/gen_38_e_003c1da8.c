/* GT PSP EBOOT 0x003c1da8 - leaf helper */
#include "gen_bulk2_38_e.h"

u8 *gen_38_e_003c1da8(void)
{
  s32 state;
  if ((gen_u8_00572260 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00572260), state != 0)))
  {
    GT_STORE_P(gen_ptr_005727b4 , gen_arru8_0048647c);
    gen_data_005727b0 = 0;
    gen_data_005727b8 = 0;
    gen_data_005727c0 = 0;
    gen_data_005727d0 = 0;
    gen_data_005727bc = 0;
    gen_data_005727cc = 0;
    gen_data_005727c8 = 0;
    gen_data_005727d8 = 0;
    GT_STORE_P(gen_ptr_005727ac , gen_tbl_004c0560);
    gen_data_005727dc = 0;
    gen_callee_00360494(gen_arru8_00572260);
  }
  return gen_arru8_005727ac;
}
