/* GT PSP EBOOT 0x000493ec - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcardriverparameter_000493ec(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_651f1a_fix75a697_0028e114(gen_arru32_004deccc, gen_str_00499160, 0x1c, gen_func_000493a0, gen_code_0004ad38, gen_code_000493c4);
    return;
  }
  return;
}
