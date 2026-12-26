/* GT PSP EBOOT 0x00440710 - leaf helper */
#include "g2x_extra.h"
u8 *gen_g2x_extra_00440710(void)
{
  s32 state;
  if ((gen_u8_00570fc8 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570fc8), state != 0)))
  {
    GT_STORE_P(gen_ptr_005732a4 , (void *) gen_arru8_004d3988);
    GT_STORE_P(gen_ptr_005732a0 , (void *) gen_arru8_005732a8);
    gen_data_0057329c = 0;
    FUN_00360494(gen_arru8_00570fc8);
  }
  return gen_arru8_0057329c;
}
