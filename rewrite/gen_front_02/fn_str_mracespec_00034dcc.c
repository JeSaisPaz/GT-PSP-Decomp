/* GT PSP EBOOT 0x00034dcc - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mracespec_00034dcc(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_calleefix1_0028e114(gen_arru32_004dec00, gen_str_00497b9c, 0x1c, gen_func_00034d70, gen_code_00035fd0, gen_code_00034d94);
    return;
  }
  return;
}
