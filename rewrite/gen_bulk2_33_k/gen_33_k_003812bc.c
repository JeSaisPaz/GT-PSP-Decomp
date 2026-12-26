/* GT PSP EBOOT 0x003812bc - leaf helper */
#include "gen_bulk2_33_k.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_33_k_003812bc(GenObj_33_k_arg0_d03d33 *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return gen_callee_00294330();
  return result;
}
