/* GT PSP EBOOT 0x00377804 - leaf helper */
#include "gen_bulk2_33_i.h"

s32 gen_33_i_00377804(GenObj_33_i_arg0_06a8a2 *value, u32 value2, u32 value3)
{
  void *handle;
  s32 state;
  handle = gen_callee_003756c4();
  state = gen_callee_0037c7fc(handle, (s32) value->f_e, value2, value3);
  if (state == (-1))
  {
    value->f_c = value->f_c & 0xefff;
    return -1;
  }
  value->f_50 = state;
  value->f_c = value->f_c | 0x1000;
  return state;
}
