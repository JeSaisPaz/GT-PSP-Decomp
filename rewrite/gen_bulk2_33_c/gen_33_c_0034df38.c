/* GT PSP EBOOT 0x0034df38 - leaf helper */
#include "gen_bulk2_33_c.h"

void *gen_33_c_0034df38(GenObj_33_c_arg0_b03c08 *value)
{
  s32 state;
  void *handle;
  state = gen_callee_0034dee8(value);
  handle = ((void *) value) + 4;
  if (state == 0)
  {
    value->f_24 = 1;
    handle = 0;
  }
  return handle;
}
