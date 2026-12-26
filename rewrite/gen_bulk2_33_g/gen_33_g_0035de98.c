/* GT PSP EBOOT 0x0035de98 - leaf helper */
#include "gen_bulk2_33_g.h"

u8 *gen_33_g_0035de98(s32 value)
{
  u8 *handle;
  GenObj_33_g_0035de98_tmp *entry;
  u32 word;
  u32 offset;
  handle = gen_callee_00331da0(value + 0x50U);
  if (handle == 0)
  {
    gen_data_0056a198 = gen_callee_00476888();
    if ((value + 0x50U) < 0x201)
    {
      offset = 0;
      word = gen_data_0056a194;
      do
      {
        if ((word & 1) == 0)
        {
          gen_data_0056a194 = gen_data_0056a194 | (1 << (offset & 0x1f));
          handle = ((void *) gen_arru8_0056a1a0) + (offset * 0x200);
          goto label_1;
        }
        offset = offset + 1;
        word = word >> 1;
      }
      while (offset != 0x20);
    }
    handle = 0;
    label_1:
    gen_callee2_004768a8(gen_data_0056a198);

    if (handle == 0)
    {
      gen_callee_0036059c();
    }
  }
  entry = gen_callee_0035e100();
  entry->f_4 = entry->f_4 + 1;
  gen_callee_00332018(handle, 0, 0x50);
  return ((void *) handle) + 0x50;
}
