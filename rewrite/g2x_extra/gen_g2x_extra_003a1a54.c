/* GT PSP EBOOT 0x003a1a54 - leaf helper */
#include "g2x_extra.h"
u8 *gen_g2x_extra_003a1a54(void)
{
  s32 state;
  if ((gen_u8_00571148 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571148), state != 0)))
  {
    if ((gen_u8_00571158 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571158), state != 0)))
    {
      if ((gen_u8_00570ff0 == '\0') && ((state = FUN_0036041c(gen_arrs8_00570ff0), state != 0)))
      {
        GT_STORE_P(gen_ptr_00571254 , (void *) gen_arru8_004bb5c0);
        GT_STORE_P(gen_ptr_00571250 , (void *) gen_arru8_00571258);
        gen_data_0057124c = 0;
        FUN_00360494(gen_arru8_00570ff0);
      }
      GT_STORE_P(gen_ptr_00571270 , (void *) gen_arru8_0057124c);
      if ((gen_u8_00571138 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571138), state != 0)))
      {
        gen_data_00571248 = 0;
        gen_data_00571244 = 0;
        gen_data_00571240 = 0;
        FUN_00360494(gen_arru8_00571138);
      }
      GT_STORE_P(gen_ptr_00571274 , (void *) gen_arru8_00571240);
      FUN_00360494(gen_arru8_00571158);
    }
    if ((gen_u8_00571150 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571150), state != 0)))
    {
      GT_STORE_P(gen_ptr_0057126c , (void *) gen_arru8_004bb5c0);
      GT_STORE_P(gen_ptr_00571268 , (void *) gen_arru8_00571270);
      gen_data_00571264 = 0;
      FUN_00360494(gen_arru8_00571150);
    }
    GT_STORE_P(gen_ptr_00571288 , (void *) gen_arru8_00571264);
    FUN_00360494(gen_arru8_00571148);
  }
  if ((gen_u8_00571140 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571140), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571284 , (void *) gen_arru8_004bb5c8);
    GT_STORE_P(gen_ptr_00571280 , (void *) gen_arru8_00571288);
    gen_data_0057127c = 0;
    FUN_00360494(gen_arru8_00571140);
  }
  return gen_arru8_0057127c;
}
