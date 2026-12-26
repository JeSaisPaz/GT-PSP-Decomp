/* GT PSP EBOOT 0x0038aebc - leaf helper */
#include "g2x_extra.h"
u8 *gen_g2x_extra_0038aebc(void)
{
  s32 state;
  if ((gen_u8_00571200 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571200), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571238 , (void *) gen_arru8_004bb5c0);
    GT_STORE_P(gen_ptr_00571234 , (void *) gen_arru8_0057123c);
    gen_data_00571230 = 0;
    FUN_00360494(gen_arru8_00571200);
  }
  return gen_arru8_00571230;
}
