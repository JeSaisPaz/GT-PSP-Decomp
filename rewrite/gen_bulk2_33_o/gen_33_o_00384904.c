/* GT PSP EBOOT 0x00384904 - leaf helper */
#include "gen_bulk2_33_o.h"

u8 *gen_33_o_00384904(void)
{
  s32 state;
  if ((gen_u8_00570ff8 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00570ff8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571000 , gen_tbl_004b8bd0);
    gen_callee_00360494(gen_arru8_00570ff8);
  }
  return gen_arru8_00571000;
}
