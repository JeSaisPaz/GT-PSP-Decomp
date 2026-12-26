/* GT PSP EBOOT 0x0031c0f0 - leaf helper */
#include "gen_bulk2_2c_n.h"

u8 *gen_2c_n_0031c0f0(void)
{
  s32 state;
  if ((gen_u8_00564b40 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00564b40), state != 0)))
  {
    gen_u8_00564b4c = 1;
    GT_STORE_P(gen_ptr_00564b48 , gen_tbl_004d54a8);
    gen_callee_00360494(gen_arru8_00564b40);
    gen_callee_00373b1c(gen_code_0031c678);
  }
  return gen_arru8_00564b48;
}
