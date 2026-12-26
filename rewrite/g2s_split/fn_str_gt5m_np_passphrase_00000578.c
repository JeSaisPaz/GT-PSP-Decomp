/* GT PSP EBOOT 0x00000578 - leaf helper */
#include "g2s_split.h"
void fn_str_gt5m_np_passphrase_00000578(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_00380c34(gen_arru32_004dd43c, gen_str_00493718, gen_arru8_004d8508);
      FUN_00380c84(gen_arru32_004dd428, gen_str_0049372c, 0x80);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_00380d4c(gen_arru32_004dd428);
    FUN_00380d5c(gen_arru32_004dd43c);
    return;
  }
  return;
}
