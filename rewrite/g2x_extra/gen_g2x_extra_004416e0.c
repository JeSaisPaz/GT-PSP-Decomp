/* GT PSP EBOOT 0x004416e0 - leaf helper */
#include "g2x_extra.h"
u8 *gen_g2x_extra_004416e0(void)
{
  s32 state;
  if ((gen_u8_00570f88 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570f88), state != 0)))
  {
    if ((gen_u8_00570f98 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570f98), state != 0)))
    {
      if ((gen_u8_00570fa8 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570fa8), state != 0)))
      {
        if ((gen_u8_00570fc8 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570fc8), state != 0)))
        {
          GT_STORE_P(gen_ptr_005732a4 , (void *) gen_arru8_004d3988);
          GT_STORE_P(gen_ptr_005732a0 , (void *) gen_arru8_005732a8);
          gen_data_0057329c = 0;
          FUN_00360494(gen_arru8_00570fc8);
        }
        GT_STORE_P(gen_ptr_005732b8 , (void *) gen_arru8_0057329c);
        FUN_00360494(gen_arru8_00570fa8);
      }
      if ((gen_u8_00570fa0 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570fa0), state != 0)))
      {
        GT_STORE_P(gen_ptr_005732b4 , (void *) gen_arru8_004d3988);
        GT_STORE_P(gen_ptr_005732b0 , (void *) gen_arru8_005732b8);
        gen_data_005732ac = 0;
        FUN_00360494(gen_arru8_00570fa0);
      }
      GT_STORE_P(gen_ptr_005732e4 , (void *) gen_arru8_005732ac);
      FUN_00360494(gen_arru8_00570f98);
    }
    if ((gen_u8_00570f90 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570f90), state != 0)))
    {
      GT_STORE_P(gen_ptr_005732e0 , (void *) gen_arru8_004d3994);
      GT_STORE_P(gen_ptr_005732dc , (void *) gen_arru8_005732e4);
      gen_data_005732d8 = 0;
      FUN_00360494(gen_arru8_00570f90);
    }
    GT_STORE_P(gen_ptr_005732f8 , (void *) gen_arru8_005732d8);
    FUN_00360494(gen_arru8_00570f88);
  }
  if ((gen_u8_00570f80 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570f80), state != 0)))
  {
    GT_STORE_P(gen_ptr_005732f4 , (void *) gen_arru8_004d3998);
    GT_STORE_P(gen_ptr_005732f0 , (void *) gen_arru8_005732f8);
    gen_data_005732ec = 0;
    FUN_00360494(gen_arru8_00570f80);
  }
  return gen_arru8_005732ec;
}
