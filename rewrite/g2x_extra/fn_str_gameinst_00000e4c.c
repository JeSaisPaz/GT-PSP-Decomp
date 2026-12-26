/* GT PSP EBOOT 0x00000e4c - leaf helper */
#include "g2x_extra.h"
void fn_str_gameinst_00000e4c(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_003195b0(gen_arru32_004ddf08, gen_str_004939fc);
      FUN_00319dec(gen_arru32_004ddeec, gen_arru8_00564a94, gen_str_00493a08, gen_arru8_004ddf08);
      FUN_0032f56c(gen_arru32_004ddee0);
      FUN_0030e180(gen_arru8_004dd9e8, gen_str_00493a28, gen_arru8_00493a48, 0x7fffffff);
      FUN_00310c80(gen_arru8_004dd938, gen_str_00493a4c, gen_arru8_00493a6c, 0);
      FUN_00310fa8(gen_arru8_004dd888, gen_arru8_00493a74, gen_arru8_00493a7c, 0);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_00310d68(gen_arru32_004dd888);
    FUN_00310c2c(gen_arru32_004dd938);
    FUN_0030dd7c(gen_arru32_004dd9e8);
    FUN_0032f5ac(gen_arru32_004ddee0);
    FUN_00319e1c(gen_arru8_004ddeec);
    return;
  }
  return;
}
