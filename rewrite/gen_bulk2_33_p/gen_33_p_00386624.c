/* GT PSP EBOOT 0x00386624 - leaf helper */
#include "gen_bulk2_33_p.h"

s32 gen_33_p_00386624(GenVt_00386624_value *value, u32 value2, u32 value3)
{
  (void) value2;
  return GT_LOAD_FN(GenVfn_00386624_1, value->f_4)(value3, value2, value3);
}
