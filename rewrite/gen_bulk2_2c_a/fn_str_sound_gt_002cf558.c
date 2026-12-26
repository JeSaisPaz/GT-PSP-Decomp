/* GT PSP EBOOT 0x002cf558 - leaf helper */
#include "gen_bulk2_2c_a.h"

void fn_str_sound_gt_002cf558(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00439f88(gen_arru32_0053c4ac, gen_str_004b0a20, gen_str_004b0a30);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00439fcc(gen_arru32_0053c4ac);
    return;
  }
  return;
}
