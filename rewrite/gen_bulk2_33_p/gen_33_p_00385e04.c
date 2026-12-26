/* GT PSP EBOOT 0x00385e04 - leaf helper */
#include "gen_bulk2_33_p.h"

u8 *gen_33_p_00385e04(void)
{
  s32 state;
  if ((gen_u8_00571118 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571118), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571120 , gen_tbl_004ba310);
    gen_callee_00360494(gen_arru8_00571118);
  }
  return gen_arru8_00571120;
}
