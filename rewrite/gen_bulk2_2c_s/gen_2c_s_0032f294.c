/* GT PSP EBOOT 0x0032f294 - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_0032f294(void)
{
  if (GT_LOAD_P(void, gen_ptr_005651e0) != 0)
  {
    gen_u8_005651e4 = 1;
    gen_callee_0032a224(GT_LOAD_P(void, gen_ptr_005651e0));
    gen_callee_0032a28c(GT_LOAD_P(void, gen_ptr_005651e0));
    GT_STORE_P(gen_ptr_005651e0 , 0);
  }
  return;
}
