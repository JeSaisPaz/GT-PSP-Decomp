/* GT PSP EBOOT 0x003922b4 - leaf helper */
#include "g2x_extra.h"
u8 *gen_g2x_extra_003922b4(void)
{
  s32 state;
  if ((gen_u8_00571088 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571088), state != 0)))
  {
    if ((gen_u8_005710f0 == '\0') && ((state = FUN_0036041c(gen_arrs8_005710f0), state != 0)))
    {
      GT_STORE_P(gen_ptr_005712b0 , (void *) gen_arru8_004bb670);
      GT_STORE_P(gen_ptr_005712ac , (void *) gen_arru8_005712b4);
      gen_data_005712a8 = 0;
      FUN_00360494(gen_arru8_005710f0);
    }
    GT_STORE_P(gen_ptr_00571330 , (void *) gen_arru8_005712a8);
    FUN_00360494(gen_arru8_00571088);
  }
  if ((gen_u8_00571080 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571080), state != 0)))
  {
    GT_STORE_P(gen_ptr_0057132c , (void *) gen_arru8_004bb930);
    GT_STORE_P(gen_ptr_00571328 , (void *) gen_arru8_00571330);
    gen_data_00571324 = 0;
    FUN_00360494(gen_arru8_00571080);
  }
  return gen_arru8_00571324;
}
