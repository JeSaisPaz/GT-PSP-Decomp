/* GT PSP EBOOT 0x0022915c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mpdinetworkuserid_0022915c(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_664319_0028e114(gen_arru32_004f2610, gen_str_004a8268, 0x1c, gen_code_0022911c, gen_code_00229758, gen_code_00229140);
    return;
  }
  return;
}
