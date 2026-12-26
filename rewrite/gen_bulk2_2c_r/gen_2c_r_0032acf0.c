/* GT PSP EBOOT 0x0032acf0 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032acf0(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_0032ae10(gen_arru32_00565124, 2, 0x100);
    gen_callee_0032ae10(gen_arru32_00565110, 2, 0x101);
    gen_callee_0032ae10(gen_arru32_005650fc, 2, 0x102);
    return;
  }
  return;
}
