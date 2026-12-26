/* GT PSP EBOOT 0x003ea9bc - leaf helper */
#include "gen_bulk2_3d_h.h"

u8 *gen_3d_h_003ea9bc(void)
{
  s32 state;
  if ((gen_u8_00572a98 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00572a98), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572ab0 , gen_arru8_00572aa4);
    gen_data_00572ab4 = 0;
    gen_data_00572aa4 = 0;
    gen_data_00572aa8 = 0;
    GT_STORE_P(gen_ptr_00572aac , gen_arru8_00572aa4);
    gen_callee_00360494(gen_arru8_00572a98);
    gen_callee_00373b1c(gen_code_0017965c);
  }
  return gen_arru8_00572aa0;
}
