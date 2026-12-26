/* GT PSP EBOOT 0x003829d8 - leaf helper */
#include "gen_bulk2_33_l.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_l_003829d8(GenObj_33_l_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_0024dc88();
  return result;
}
