/* GT PSP EBOOT 0x0033e0d0 - reset object data and clear its active flag */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_0033e0d0(GenObj_33_a_nt_arg0_bc2136 *object)
{
  gen_callee2_0033daf4(object, -1);
  object->f_b9 = 0;
  return 1;
}
