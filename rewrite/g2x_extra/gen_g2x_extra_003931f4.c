/* GT PSP EBOOT 0x003931f4 - leaf helper */
#include "g2x_extra.h"
u8 *gen_g2x_extra_003931f4(void)
{
  s32 state;
  if ((gen_u8_005710a8 == '\0') && ((state = FUN_0036041c(gen_arrs8_005710a8), state != 0)))
  {
    if ((gen_u8_005710f0 == '\0') && ((state = FUN_0036041c(gen_arrs8_005710f0), state != 0)))
    {
      GT_STORE_P(gen_ptr_005712b0 , (void *) gen_arru8_004bb670);
      GT_STORE_P(gen_ptr_005712ac , (void *) gen_arru8_005712b4);
      gen_data_005712a8 = 0;
      FUN_00360494(gen_arru8_005710f0);
    }
    GT_STORE_P(gen_ptr_005713bc , (void *) gen_arru8_005712a8);
    if ((gen_u8_00571008 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571008), state != 0)))
    {
      gen_data_005713a8 = 0;
      gen_data_005713a4 = 0;
      gen_data_005713a0 = 0;
      FUN_00360494(gen_arru8_00571008);
    }
    GT_STORE_P(gen_ptr_005713c0 , (void *) gen_arru8_005713a0);
    FUN_00360494(gen_arru8_005710a8);
  }
  if ((gen_u8_005710a0 == '\0') && ((state = FUN_0036041c(gen_arrs8_005710a0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005713b8 , (void *) gen_arru8_004bba88);
    GT_STORE_P(gen_ptr_005713b4 , (void *) gen_arru8_005713bc);
    gen_data_005713b0 = 0;
    FUN_00360494(gen_arru8_005710a0);
  }
  return gen_arru8_005713b0;
}
