/* GT PSP EBOOT 0x0021d634 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_msoundeffect_0021d634(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_664319_0028e114(gen_arru32_004f248c, gen_str_004a68bc, 0x20, gen_code_0021d4dc, gen_code_0021dc3c, gen_code_0021d500);
    return;
  }
  return;
}
