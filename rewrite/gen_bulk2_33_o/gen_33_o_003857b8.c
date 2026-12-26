/* GT PSP EBOOT 0x003857b8 - leaf helper */
#include "gen_bulk2_33_o.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_o_003857b8(GenObj_33_o_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_00049394();
  return result;
}
