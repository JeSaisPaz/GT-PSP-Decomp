/* GT PSP EBOOT 0x00350984 - leaf helper */
#include "gen_bulk2_33_d.h"

GenObj_33_d_00350984_ptr *gen_33_d_00350984(u32 value, u32 value2, s32 value3)
{
  u32 offset;
  GenObj_33_d_00350984_ptr *entry;
  GenObj_33_d_00350984_ptr *entry2;
  u32 word;
  s32 offset2;
  s32 offset3;
  offset = (value3 + 0x3ffU) & 0xfffffc00;
  entry = gen_callee_00350884(value, offset);
  if (entry != 0)
  {
    if (offset == entry->f_8)
    {
      gen_callee_003508e4(value, entry);
      entry->f_0 = value2;
      return entry;
    }
    entry2 = gen_callee_00350810(value, entry);
    if (entry2 != 0)
    {
      gen_callee2_003508e4(value, entry);
      word = entry->f_4;
      entry2->f_8 = offset;
      entry2->f_4 = word;
      offset3 = entry->f_4;
      offset2 = entry->f_8;
      entry2->f_0 = value2;
      entry->f_4 = offset + offset3;
      entry->f_8 = offset2 - offset;
      gen_callee_00350940(value, entry);
      return entry2;
    }
  }
  return 0;
}
