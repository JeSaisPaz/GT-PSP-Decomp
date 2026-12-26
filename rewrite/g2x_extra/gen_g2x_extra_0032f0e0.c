/* GT PSP EBOOT 0x0032f0e0 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_0032f0e0(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_0032eec4(gen_arru32_005651b4);
      FUN_0031d8d4(gen_arru32_005651d0, GT_LOAD_P(void, gen_ptr_004dcd9c), gen_arru8_005651b4);
      GT_STORE_P(gen_ptr_005651c8 , GT_LOAD_P(void, gen_ptr_005733f0));
      GT_STORE_P(gen_ptr_005733f0 , (void *) gen_arru8_005651c8);
      GT_STORE_P(gen_ptr_005651cc , (void *) gen_arru8_005651d0);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_0031d8e8(gen_arru8_005651d0);
    FUN_0032ef64(gen_arru32_005651b4);
    return;
  }
  return;
}
