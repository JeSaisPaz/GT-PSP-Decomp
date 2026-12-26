/* GT PSP EBOOT 0x000c3fd8 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c3fd8_op(u32 value, GenObj_rem_arg1_03ffee *value2)
{
  s32 state;
  if ((gen_u8_004dfba8 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_004dfba8), state != 0)))
  {
    GT_STORE_P(gen_ptr_004dfbc0 , gen_tbl_004bf468);
    gen_callee_00360494(gen_arru8_004dfba8);
    gen_callee_00373b1c(gen_code_000c4954);
  }
  gen_callee_000c3908(value, value2->f_1c);
  gen_callee_002eddc8(value2->f_4, gen_arru8_004dfbc0, 0x10000);
  return;
}
