/* GT PSP EBOOT 0x00323684 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00323684(GenObj_2c_p_arg0_9f5c47 *value)
{
  if (value->f_3e == 0)
  {
    return;
  }
  if (((u16) value->f_3c) == 0)
  {
    gen_callee_00323488(value);
    return;
  }
  gen_callee_003235a4(value);
  return;
}
