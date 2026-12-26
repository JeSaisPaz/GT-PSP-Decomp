/* GT PSP EBOOT 0x00009dc0 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mracedisplayface_00009dc0(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee2fix1_0028e114(gen_arru32_004de9d4, gen_str_004946a4, 0xf0, gen_func_00009b54, gen_code_0000bbf4, gen_code_00009b78);
    gen_data_004de9fc = 0;
    gen_data_004de9f0 = 0;
    gen_data_004de9f4 = 0;
    gen_data_004de9f8 = 0;
  }
  return;
}
