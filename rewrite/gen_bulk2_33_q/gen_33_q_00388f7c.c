/* GT PSP EBOOT 0x00388f7c - leaf helper */
#include "gen_bulk2_33_q.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_q_00388f7c(GenObj_33_q_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_00280c8c();
  return result;
}
