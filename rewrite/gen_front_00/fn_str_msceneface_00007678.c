/* GT PSP EBOOT 0x00007678 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_msceneface_00007678(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00384ba0(gen_arru32_004de998, gen_str_00494420, 0);
      gen_callee_0028e114(gen_arru32_004de980, gen_str_00494430, 0xf0, gen_arru8_00007648, gen_code_00008578, gen_arru8_0000766c);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00384c48(gen_arru32_004de998);
    return;
  }
  return;
}
