/* GT PSP EBOOT 0x002cdb70 - release and reset the selected embedded subobject */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cdb70(GenObj_2c_a_arg0_eb6779 *value, float fvalue2)
{
  u8 *base = (u8 *)value;
  gen_callee_0034b47c(base + (value->f_1c0 * 0x50) + 0x80, fvalue2);
  gen_callee_0034a994(value, base + 0x40, base + (value->f_1c0 * 0x50) + 0x80);
  return;
}
