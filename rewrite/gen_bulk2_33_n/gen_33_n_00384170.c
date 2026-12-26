/* GT PSP EBOOT 0x00384170 - leaf helper */
#include "gen_bulk2_33_n.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_n_00384170(GenObj_33_n_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_0019eb50();
  return result;
}
