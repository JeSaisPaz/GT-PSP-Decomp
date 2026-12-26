/* GT PSP EBOOT 0x003842b0 - leaf helper */
#include "gen_bulk2_33_n.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_n_003842b0(GenObj_33_n_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_001c00a0();
  return result;
}
