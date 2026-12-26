/* GT PSP EBOOT 0x0031b028 - leaf helper */
#include "gen_bulk2_2c_n.h"

u8 *gen_2c_n_0031b028(void)
{
  s32 state;
  if ((gen_u8_00564b30 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00564b30), state != 0)))
  {
    gen_u8_00564b3c = 1;
    GT_STORE_P(gen_ptr_00564b38 , gen_tbl_004d5438);
    gen_callee_00360494(gen_arru8_00564b30);
    gen_callee_00373b1c(gen_code_0031b118);
  }
  return gen_arru8_00564b38;
}
