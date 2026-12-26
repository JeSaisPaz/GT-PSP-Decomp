/* GT PSP EBOOT 0x00384e58 - leaf helper */
#include "gen_bulk2_33_o.h"

u8 *gen_33_o_00384e58(void)
{
  s32 state;
  if ((gen_u8_005710f8 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005710f8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571100 , gen_tbl_004b8d90);
    gen_callee_00360494(gen_arru8_005710f8);
  }
  return gen_arru8_00571100;
}
