/* GT PSP EBOOT 0x0030871c - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_0030871c(GenObj_2c_i_arg0_77e3cc *value)
{
  GenObj_2c_i_0030871c_ptr *entry;
  u32 result;
  if (value->f_16 != '\0')
  {
    value->f_16_u8 = 0;
    entry = gen_callee_0030843c(value);
    if (entry != 0)
    {
      result = GT_LOAD_FN(GenVfn_0030871c_1, GT_LOAD_P(GenVt_0030871c_ptr, entry->f_0)->f_78)(entry, value);
      return result;
    }
  }
  return 0xffffffff;
}
