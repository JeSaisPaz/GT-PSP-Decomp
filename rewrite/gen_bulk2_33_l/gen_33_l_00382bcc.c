/* GT PSP EBOOT 0x00382bcc - leaf helper */
#include "gen_bulk2_33_l.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_l_00382bcc(GenObj_33_l_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_00281448();
  return result;
}
