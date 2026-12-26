/* GT PSP EBOOT 0x003852b0 - leaf helper */
#include "gen_bulk2_33_o.h"

u8 *gen_33_o_003852b0(void)
{
  s32 state;
  if ((gen_u8_00571108 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571108), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571110 , gen_tbl_004b8fe8);
    gen_callee_00360494(gen_arru8_00571108);
  }
  return gen_arru8_00571110;
}
