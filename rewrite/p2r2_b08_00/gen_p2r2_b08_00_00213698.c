/* GT PSP EBOOT 0x00213698 - leaf helper */
#include "p2r2_b08_00.h"
u8 *gen_p2r2_b08_00_00213698(void)
{
  s32 state;
  if ((gen_u8_004f2278 == '\0') && ((state = FUN_8ad3_0036041c(gen_arrs8_004f2278), state != 0)))
  {
    GT_STORE_P(gen_ptr_004f2284 , (GT_PTR32(void) *) gen_arru8_004f2280);
    GT_STORE_P(gen_ptr_004f2280 , (GT_PTR32(void) *) gen_arru8_004f2280);
    FUN_00360494(gen_arru8_004f2278);
    FUN_00373b1c(gen_code_00213704);
  }
  return gen_arru8_004f2280;
}
