/* GT PSP EBOOT 0x00385cb8 - leaf helper */
#include "gen_bulk2_33_p.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_p_00385cb8(GenObj_33_p_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_00013918();
  return result;
}
