/* GT PSP EBOOT 0x00313698 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_00313698(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_003168e4(gen_arru32_0055eb2c, gen_code_00313044, 0);
      gen_callee_00313604(gen_arru32_0055d12c);
      gen_callee_00324d34(gen_arru8_0055d100);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00324be0(gen_arru8_0055d100);
    gen_callee_00313178(gen_arru32_0055d12c);
    return;
  }
  return;
}
