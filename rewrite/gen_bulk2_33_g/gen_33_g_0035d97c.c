/* GT PSP EBOOT 0x0035d97c - leaf helper */
#include "gen_bulk2_33_g.h"

GenObj_33_g_arg0_fab0d9 *gen_33_g_0035d97c(GenObj_33_g_arg0_fab0d9 *object, s32 value2)
{
  s32 state;
  u32 *handle;
  s32 *handle2;
  state = gen_callee_0035d534(object);
  if ((state == 0) && (value2 != 0))
  {
    handle = gen_callee_00373d40();
    *handle = 0;
    do
    {
      state = gen_callee_0035d974(object);
      if (state == 0)
      {
        object->f_0 = value2;
        object->f_4 = 0;
        return object;
      }
      handle2 = gen_callee_00373d40();
    }
    while ((*handle2) == 4);
  }
  return 0;
}
