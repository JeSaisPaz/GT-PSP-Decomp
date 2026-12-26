/* GT PSP EBOOT 0x0016fcd0 - leaf helper */
#include "b05_ui_01.h"
void fn_str_mwatcher_0016fcd0(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0306_0028e114(gen_arru32_004eff68, gen_str_0049ebac, 0x28, gen_code_0016fb5c, gen_code_00170298, gen_code_0016fb80);
    return;
  }
  return;
}
