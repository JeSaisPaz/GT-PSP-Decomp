/* GT PSP EBOOT 0x000013d4 - leaf helper */
#include "g2s_split.h"
void fn_str_availablelanguages_000013d4(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_00380e84(gen_arru32_004de888, gen_str_00493b54, gen_str_00493b68);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_00380fac(gen_arru32_004de888);
    return;
  }
  return;
}
