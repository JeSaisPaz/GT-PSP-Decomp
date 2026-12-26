/* GT PSP EBOOT 0x00441b50 - leaf helper */
#include "g2m_b17.h"
u8 *gen_g2m_b17_00441b50(void *object1)
{
  (void) object1;
  s32 state;
  if ((gen_u8_00570f58 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570f58), state != 0)))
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
    GT_STORE_P(gen_ptr_00573320 , (void *) gen_arru8_005732d8);
    if ((gen_u8_00570fc0 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570fc0), state != 0)))
    {
      GT_STORE_P(gen_ptr_00573294 , (void *) gen_arru8_004d3988);
      GT_STORE_P(gen_ptr_00573290 , (void *) gen_arru8_00573298);
      gen_data_0057328c = 0;
      FUN_00360494(gen_arru8_00570fc0);
    }
    GT_STORE_P(gen_ptr_00573324 , (void *) gen_arru8_0057328c);
    FUN_00360494(gen_arru8_00570f58);
  }
  if ((gen_u8_00570f50 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570f50), state != 0)))
  {
    GT_STORE_P(gen_ptr_0057331c , (void *) gen_arru8_004d39a0);
    GT_STORE_P(gen_ptr_00573318 , (void *) gen_arru8_00573320);
    gen_data_00573314 = 0;
    FUN_00360494(gen_arru8_00570f50);
  }
  return gen_arru8_00573314;
}
