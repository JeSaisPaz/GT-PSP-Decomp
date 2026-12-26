/* GT PSP EBOOT 0x003a1954 - leaf helper */
#include "g2x_extra.h"
u8 *gen_g2x_extra_003a1954(void)
{
  s32 state;
  if ((gen_u8_00571058 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571058), state != 0)))
  {
    if ((gen_u8_005710f0 == '\0') && ((state = FUN_0036041c(gen_arrs8_005710f0), state != 0)))
    {
      GT_STORE_P(gen_ptr_005712b0 , (void *) gen_arru8_004bb670);
      GT_STORE_P(gen_ptr_005712ac , (void *) gen_arru8_005712b4);
      gen_data_005712a8 = 0;
      FUN_00360494(gen_arru8_005710f0);
    }
    GT_STORE_P(gen_ptr_00571e50 , (void *) gen_arru8_005712a8);
    FUN_00360494(gen_arru8_00571058);
  }
  if ((gen_u8_00571050 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571050), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571e4c , (void *) gen_arru8_004bd6b0);
    GT_STORE_P(gen_ptr_00571e48 , (void *) gen_arru8_00571e50);
    gen_data_00571e44 = 0;
    FUN_00360494(gen_arru8_00571050);
  }
  return gen_arru8_00571e44;
}
