/* GT PSP EBOOT 0x00001320 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00001320(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_002cc9ac(gen_arru32_004de7f4);
      gen_callee_002beb20(gen_arru8_004de7f0, gen_arru8_004de7f4, gen_tbl_004d85ac);
      gen_callee_002beb64(gen_arru32_004de7e8, gen_arru8_00001238, 0);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_002cc9ec(gen_arru32_004de7f4);
    return;
  }
  return;
}
