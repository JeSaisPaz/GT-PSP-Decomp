/* GT PSP EBOOT 0x00383598 - leaf helper */
#include "gen_bulk2_33_m.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_m_00383598(GenObj_33_m_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_0027ced0();
  return result;
}
