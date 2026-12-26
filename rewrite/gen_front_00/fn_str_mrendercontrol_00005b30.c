/* GT PSP EBOOT 0x00005b30 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mrendercontrol_00005b30(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee2fix1_0028e114(gen_arru32_004de92c, gen_str_004941ec, 0x120, gen_func_00005af8, gen_arru8_00006240, gen_arru8_00005b1c);
    return;
  }
  return;
}
