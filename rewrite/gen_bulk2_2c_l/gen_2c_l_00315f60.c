/* GT PSP EBOOT 0x00315f60 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00315f60(GenObj_2c_l_arg0_b21955 *value)
{
  if (value->f_60 != '\0')
  {
    value->f_60_u8 = 0;
    gen_callee2_00324c74(value);
    gen_callee_0031799c(value->f_5c);
    value->f_5c = 0;
  }
  return;
}
