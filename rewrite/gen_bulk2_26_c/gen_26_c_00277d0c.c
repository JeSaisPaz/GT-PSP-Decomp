/* GT PSP EBOOT 0x00277d0c - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_00277d0c(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_003304b0(gen_arru8_004fb450);
      gen_callee_0028e114(gen_arru32_004fb434, gen_str_004ad31c, 0x38, gen_code_00277c90, gen_code_0027b134, gen_code_00277cb4);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex(gen_arru8_004fb450);
    return;
  }
  return;
}
