/* GT PSP EBOOT 0x002d0fe8 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002d0fe8(s32 value, s32 value2)
{
  GenObj_2c_a_002d0fe8_ptr *entry;
  s32 offset;
  u32 *cursor;
  u32 *cursor2;
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_0031c95c(gen_arru32_0053c580, gen_arru8_0048c808, 2);
    cursor = gen_arru32_0053c4e4;
    gen_data_0053c57c = 0;
    cursor2 = gen_arru32_0053c4e4;
    gen_data_0053c56c = 0;
    gen_data_0053c570 = 0;
    gen_data_0053c574 = 0;
    gen_data_0053c578 = 0;
    do
    {
      *cursor2 = 0;
      entry = (void *) (cursor + 1);
      offset = 4;
      do
      {
        offset = offset + (-1);
        entry->f_0 = 0;
        entry->f_4 = 0;
        entry->f_8 = 0;
        entry->f_c = 0;
        entry = ((void *) entry) + 0x10;
      }
      while (offset != 0);
      cursor = cursor + 0x11;
      cursor2 = cursor2 + 0x11;
    }
    while (cursor != gen_arru32_0053c56c);
  }
  return;
}
