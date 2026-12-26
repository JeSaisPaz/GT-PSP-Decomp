/* GT PSP EBOOT 0x00059bf4 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00059bf4(GenObj_front_04_arg0_24e955 *value, u32 value2_word, void *value3, s32 *object4)
{
  u8 value2 = (u8) value2_word;
  GenObj_front_04_00059bf4_tmp *entry;
  void *cursor;
  GenObj_front_04_00059bf4_tmp3 *entry2;
  s32 offset;
  value->f_16 = 1;
  if (value3 == 0)
  {
    value->f_15 = 1;
  }
  else
  {
    entry = ((void *) value) + 0x50;
    gen_callee_cd71ef_000a2c18(entry, value3);
    value->f_15 = 0;
    gen_callee_ff4da1_000a1938(entry, value2);
    gen_callee_5e9de0_000a2c18(((void *) value) + 0x120, entry);
  }
  if (object4 != 0)
  {
    offset = 0;
    cursor = ((void *) value) + 0x58;
    entry = (void *) value;
    entry2 = (void *) value;
    do
    {
      if ((*object4) == 0)
      {
        entry->f_40 = 0;
      }
      else
        if (value3 == 0)
      {
        entry->f_40 = 0;
      }
      else
      {
        gen_callee_954852_00093470((void *) cursor, gt_ptr_from_u32((u32) *object4));
        entry->f_40 = 1;
      }
      offset = offset + 1;
      entry2->f_44 = 0xffffffff;
      cursor = cursor + 0x30;
      object4 = ((void *) object4) + 4;
      entry2 = ((void *) entry2) + 4;
      entry = ((void *) entry) + 1;
    }
    while (offset != 2);
  }
  value->f_24 = 0xffffffff;
  value->f_1c = 0xffffffff;
  value->f_20 = 0xffffffff;
  return;
}
