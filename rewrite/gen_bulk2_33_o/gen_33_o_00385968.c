/* GT PSP EBOOT 0x00385968 - leaf helper */
#include "gen_bulk2_33_o.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_o_00385968(GenObj_33_o_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_0003d738();
  return result;
}
