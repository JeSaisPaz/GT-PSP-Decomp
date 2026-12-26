/* GT PSP EBOOT 0x002ec910 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002ec910(u32 value)
{
  s32 offset;
  offset = 0;
  if (0 < ((s32) gen_data_0053e014))
  {
    do
    {
      gen_callee_002ec7c8(offset, value);
      offset = offset + 1;
    }
    while (((s32) (((u32) offset))) < ((s32) gen_data_0053e014));
  }
  return;
}
