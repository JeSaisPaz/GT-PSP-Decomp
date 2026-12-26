/* GT PSP EBOOT 0x003923b4 - leaf helper */
#include "g2x_extra.h"
u8 *gen_g2x_extra_003923b4(void)
{
  s32 state;
  if ((gen_u8_00571018 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571018), state != 0)))
  {
    if ((gen_u8_005710f0 == '\0') && ((state = FUN_0036041c(gen_arrs8_005710f0), state != 0)))
    {
      GT_STORE_P(gen_ptr_005712b0 , (void *) gen_arru8_004bb670);
      GT_STORE_P(gen_ptr_005712ac , (void *) gen_arru8_005712b4);
      gen_data_005712a8 = 0;
      FUN_00360494(gen_arru8_005710f0);
    }
    GT_STORE_P(gen_ptr_00571358 , (void *) gen_arru8_005712a8);
    FUN_00360494(gen_arru8_00571018);
  }
  if ((gen_u8_00571010 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571010), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571354 , (void *) gen_arru8_004bb938);
    GT_STORE_P(gen_ptr_00571350 , (void *) gen_arru8_00571358);
    gen_data_0057134c = 0;
    FUN_00360494(gen_arru8_00571010);
  }
  return gen_arru8_0057134c;
}
