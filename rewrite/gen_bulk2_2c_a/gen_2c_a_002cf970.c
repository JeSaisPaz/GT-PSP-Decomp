/* GT PSP EBOOT 0x002cf970 - leaf helper */
#include "gen_bulk2_2c_a.h"

s32 gen_2c_a_002cf970(GenObj_2c_a_arg0_628068 *value, void *value2)
{
  s32 state;
  void *handle;
  GenObj_2c_a_002cf970_ptr *entry;
  s32 offset;
  s32 state2;
  state2 = value->f_10;
  if (state2 == 0)
  {
    label_1:
    offset = -1;

  }
  else
  {
    entry = GT_LOAD_P(GenObj_2c_a_002cf970_ptr, value->f_14);
    offset = 0;
    handle = GT_LOAD_P(void, entry->f_0);
    while (1)
    {
      entry = ((void *) entry) + 0x30;
      state = gen_callee2_00331fd8(handle, value2);
      if (state == 0)
        break;
      offset = offset + 1;
      if (offset == state2)
        goto label_1;
      handle = GT_LOAD_P(void, entry->f_0);
    }

  }
  return offset;
}
