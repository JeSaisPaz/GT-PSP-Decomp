/* GT PSP EBOOT 0x00001090 - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_00001090(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_002c52c4(gen_arru32_004de6b0);
      FUN_002c4c0c(gen_arru32_004de6a4);
      FUN_002b6484(gen_arru32_004de654);
      FUN_002c2a40(gen_arru32_004de638);
      FUN_002c0510(gen_arru32_004de61c);
      FUN_002c458c(gen_arru32_004de600, 0);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_002c45dc(gen_arru32_004de600);
    FUN_002c05b0(gen_arru32_004de61c);
    FUN_002c2ae0(gen_arru32_004de638);
    FUN_002b6504(gen_arru32_004de654);
    FUN_002c4c4c(gen_arru32_004de6a4);
    FUN_002c5304(gen_arru32_004de6b0);
    return;
  }
  return;
}
