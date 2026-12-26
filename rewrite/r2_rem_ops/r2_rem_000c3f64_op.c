/* GT PSP EBOOT 0x000c3f64 - leaf helper */
#include "r2_rem_ops.h"

u8 *r2_rem_000c3f64_op(void)
{
  s32 state;
  if ((gen_u8_004dfbb0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_004dfbb0), state != 0)))
  {
    gen_data_004dfbbc = 0;
    GT_STORE_P(gen_ptr_004dfbb8 , gen_tbl_004bf438);
    gen_callee_00360494(gen_arru8_004dfbb0);
    gen_callee_00373b1c(gen_code_000c4940);
  }
  return gen_arru8_004dfbb8;
}
