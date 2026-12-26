/* GT PSP EBOOT 0x000c6548 - leaf helper */
#include "r2_rem_ops.h"

u8 *r2_rem_000c6548_op(void)
{
  s32 state;
  if ((gen_u8_004e2df0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_004e2df0), state != 0)))
  {
    gen_data_004e2dfc = 0;
    GT_STORE_P(gen_ptr_004e2df8 , gen_tbl_004bf488);
    gen_callee_00360494(gen_arru8_004e2df0);
    gen_callee_00373b1c(gen_code_000c6654);
  }
  return gen_arru8_004e2df8;
}
