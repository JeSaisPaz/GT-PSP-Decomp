/* GT PSP EBOOT 0x003920b4 - leaf helper */
#include "g2x_extra.h"
u8 *gen_g2x_extra_003920b4(void)
{
  s32 state;
  if ((gen_u8_00571098 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571098), state != 0)))
  {
    if ((gen_u8_005710f0 == '\0') && ((state = FUN_0036041c(gen_arrs8_005710f0), state != 0)))
    {
      GT_STORE_P(gen_ptr_005712b0 , (void *) gen_arru8_004bb670);
      GT_STORE_P(gen_ptr_005712ac , (void *) gen_arru8_005712b4);
      gen_data_005712a8 = 0;
      FUN_00360494(gen_arru8_005710f0);
    }
    GT_STORE_P(gen_ptr_00571344 , (void *) gen_arru8_005712a8);
    FUN_00360494(gen_arru8_00571098);
  }
  if ((gen_u8_00571090 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571090), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571340 , (void *) gen_arru8_004bb934);
    GT_STORE_P(gen_ptr_0057133c , (void *) gen_arru8_00571344);
    gen_data_00571338 = 0;
    FUN_00360494(gen_arru8_00571090);
  }
  return gen_arru8_00571338;
}
