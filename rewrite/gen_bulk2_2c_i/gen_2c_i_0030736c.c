/* GT PSP EBOOT 0x0030736c - leaf helper */
#include "gen_bulk2_2c_i.h"

GenObj_2c_i_0030736c_tmp *gen_2c_i_0030736c(u32 value, u32 value2, u8 *object3, s32 *object4)
{
  GenFrame_0030736c frame;
  GenObj_2c_i_0030736c_tmp *entry;
  s32 state;
  void *handle;
  entry = gen_callee_0030734c(value, value2, object4);
  if (entry != 0)
  {
    state = gen_callee_00307104(entry);
    if (state == 0)
    {
      *object3 = 0;
    }
    else
    {
      state = entry->f_4;
      handle = gen_callee_00331840(0x10, -state);
      gen_callee_00322b74(frame.f_1850, handle, entry, 1);
      gen_callee_00320db4(frame.f_1850);
      *object3 = 1;
      entry = handle;
      if (object4 != 0)
      {
        *object4 = -state;
      }
    }
  }
  return entry;
}
