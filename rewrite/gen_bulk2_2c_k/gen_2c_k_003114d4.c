/* GT PSP EBOOT 0x003114d4 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_003114d4(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00324dcc(gen_arru8_00543840);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00324dc4(gen_arru8_00543840);
    return;
  }
  return;
}
