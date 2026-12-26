/* GT PSP EBOOT 0x00025370 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_morganizer_00025370(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00324dcc(gen_arru8_004deb64);
      gen_data_004deb60 = 0;
      gen_data_004deb5c = 0;
      gen_calleefix1_0028e114(gen_arru32_004deb40, gen_str_0049629c, 0x20, gen_func_000252dc, gen_code_000293d8, gen_code_00025300);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    if (gen_data_004deb5c != 0)
    {
      gen_callee_00257930(gen_data_004deb5c);
    }
    if (gen_data_004deb60 != 0)
    {
      gen_callee_00257930(gen_data_004deb60);
    }
    gen_callee_00324dc4(gen_arru8_004deb64);
    return;
  }
  return;
}
