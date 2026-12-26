/* GT PSP EBOOT 0x00441cb8 - leaf helper */
#include "g2m_b17.h"
u8 *gen_g2m_b17_00441cb8(void *object1)
{
  (void) object1;
  s32 state;
  if ((gen_u8_00570fb8 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570fb8), state != 0)))
  {
    if ((gen_u8_00570fc8 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570fc8), state != 0)))
    {
      GT_STORE_P(gen_ptr_005732a4 , (void *) gen_arru8_004d3988);
      GT_STORE_P(gen_ptr_005732a0 , (void *) gen_arru8_005732a8);
      gen_data_0057329c = 0;
      FUN_00360494(gen_arru8_00570fc8);
    }
    GT_STORE_P(gen_ptr_005732cc , (void *) gen_arru8_0057329c);
    if ((gen_u8_00570fc0 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570fc0), state != 0)))
    {
      GT_STORE_P(gen_ptr_00573294 , (void *) gen_arru8_004d3988);
      GT_STORE_P(gen_ptr_00573290 , (void *) gen_arru8_00573298);
      gen_data_0057328c = 0;
      FUN_00360494(gen_arru8_00570fc0);
    }
    GT_STORE_P(gen_ptr_005732d0 , (void *) gen_arru8_0057328c);
    FUN_00360494(gen_arru8_00570fb8);
  }
  if ((gen_u8_00570fb0 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570fb0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005732c8 , (void *) gen_arru8_004d398c);
    GT_STORE_P(gen_ptr_005732c4 , (void *) gen_arru8_005732cc);
    gen_data_005732c0 = 0;
    FUN_00360494(gen_arru8_00570fb0);
  }
  return gen_arru8_005732c0;
}
