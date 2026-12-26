/* GT PSP EBOOT 0x0022e404 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022e404(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_664319_0028e114(gen_arru32_004f268c, gen_arru8_004a8b74, 0x430, gen_code_0022e278, gen_code_0022ed08, gen_code_0022e29c);
    return;
  }
  return;
}
