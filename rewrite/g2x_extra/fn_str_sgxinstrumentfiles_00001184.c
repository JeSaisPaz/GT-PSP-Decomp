/* GT PSP EBOOT 0x00001184 - leaf helper */
#include "g2x_extra.h"
void fn_str_sgxinstrumentfiles_00001184(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_00380e84(gen_arru32_004de6d0, gen_str_00493aa4, gen_tbl_00493abc);
      FUN_00380ed4(gen_arru32_004de6bc, gen_str_00493ac0, gen_tbl_004d85a0);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_00380f9c(gen_arru32_004de6bc);
    FUN_00380fac(gen_arru32_004de6d0);
    return;
  }
  return;
}
