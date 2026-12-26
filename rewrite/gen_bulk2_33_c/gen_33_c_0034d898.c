/* GT PSP EBOOT 0x0034d898 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034d898(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00357b0c(gen_arru8_005655a8);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00357714(gen_arru8_005655a8);
    return;
  }
  return;
}
