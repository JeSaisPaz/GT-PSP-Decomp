/* GT PSP EBOOT 0x003840d0 - leaf helper */
#include "gen_bulk2_33_n.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_n_003840d0(GenObj_33_n_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_0016fb48();
  return result;
}
