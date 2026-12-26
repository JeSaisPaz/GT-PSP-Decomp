/* GT PSP EBOOT 0x0035d718 - leaf helper */
#include "gen_bulk2_33_g.h"

s32 gen_33_g_0035d718(void *value, u32 value2, u32 value3)
{
  u32 result;
  s32 state;
  s32 *handle;
  do
  {
    result = gen_callee_0035d664(value);
    state = gen_callee_0037a894(result, value2, value3);
    if (state != (-1))
    {
      return state;
    }
    handle = gen_callee_00373d40();
  }
  while ((*handle) == 4);
  return -1;
}
