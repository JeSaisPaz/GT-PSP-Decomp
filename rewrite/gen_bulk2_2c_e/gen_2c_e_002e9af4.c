/* GT PSP EBOOT 0x002e9af4 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e9af4(void)
{
  s32 state;
  s32 offset;
  s32 word;
  offset = 0;
  if (0 < ((s32) gen_data_0053df4c))
  {
    do
    {
      state = gen_callee2_002e9a20(offset, 0);
      word = offset + 1;
      if (state != 0)
      {
        gen_callee_002e9ac4(offset);
      }
      offset = word;
    }
    while (((s32) (((u32) word))) < ((s32) gen_data_0053df4c));
  }
  return;
}
