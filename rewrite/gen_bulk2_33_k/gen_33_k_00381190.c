/* GT PSP EBOOT 0x00381190 - leaf helper */
#include "gen_bulk2_33_k.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_k_00381190(GenObj_33_k_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_0028c35c();
  return result;
}
