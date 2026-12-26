/* GT PSP EBOOT 0x00218184 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_musbpspcommpsp_00218184(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_664319_0028e114(gen_arru32_004f2430, gen_str_004a61e8, 0x1c, gen_code_002180c4, gen_code_002186f8, gen_code_002180e8);
    return;
  }
  return;
}
