/* GT PSP EBOOT 0x00386600 - leaf helper */
#include "gen_bulk2_33_p.h"

void gen_33_p_00386600(GenVt_00386600_value *value, u32 value2, u32 value3)
{
  GT_LOAD_FN(GenVfn_00386600_1, value->f_4)(value2, value3, value3);
  return;
}
