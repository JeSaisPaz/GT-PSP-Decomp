/* GT PSP EBOOT 0x003a0ff0 - leaf helper */
#include "g2x_extra.h"
u8 *gen_g2x_extra_003a0ff0(void)
{
  s32 state;
  if ((gen_u8_00571038 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571038), state != 0)))
  {
    if ((gen_u8_005710f0 == '\0') && ((state = FUN_0036041c(gen_arrs8_005710f0), state != 0)))
    {
      GT_STORE_P(gen_ptr_005712b0 , (void *) gen_arru8_004bb670);
      GT_STORE_P(gen_ptr_005712ac , (void *) gen_arru8_005712b4);
      gen_data_005712a8 = 0;
      FUN_00360494(gen_arru8_005710f0);
    }
    GT_STORE_P(gen_ptr_00571e30 , (void *) gen_arru8_005712a8);
    FUN_00360494(gen_arru8_00571038);
  }
  if ((gen_u8_00571030 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571030), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571e2c , (void *) gen_arru8_004bd450);
    GT_STORE_P(gen_ptr_00571e28 , (void *) gen_arru8_00571e30);
    gen_data_00571e24 = 0;
    FUN_00360494(gen_arru8_00571030);
  }
  return gen_arru8_00571e24;
}
