/* GT PSP EBOOT 0x00323ae8 - walk a two-byte command stream and validate its table entries */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00323ae8(GenObj_2c_p_arg0_b08003 *object)
{
  u16 *cursor = GT_LOAD_P(void, object->f_20);
  u16 *end = GT_LOAD_P(void, object->f_2c);
  u16 *following;
  u16 lookup_index;
  u16 word;
  GenObj_2c_p_00323ae8_tmp *entry;

  while (1)
  {
    do
    {
      if (cursor == end)
      {
        return 1;
      }
      lookup_index = cursor[0];
      entry = GT_LOAD_P(GenObj_2c_p_00323ae8_tmp, object->f_40) + lookup_index;
      following = cursor + 1;
      entry = gen_callee2_003238a0(object, entry->f_c, (s32)entry->f_e);
      if (entry == 0)
      {
        return 0;
      }
      cursor = following;
    }
    while (lookup_index < 0x101);
    if (gen_arru8_0048f6bf[lookup_index] != 0)
    {
      following = cursor + 1;
      entry = gen_callee2_003238a0(object, (u32)cursor[0], (s32)((s8)gen_arru8_0048f6bf[lookup_index]));
      if (entry == 0)
      {
        return 0;
      }
    }
    word = following[0];
    entry = GT_LOAD_P(GenObj_2c_p_00323ae8_tmp, object->f_48) + word;
    entry = gen_callee2_003238a0(object, entry->f_c, (s32)entry->f_e);
    if (entry == 0)
    {
      break;
    }
    cursor = following + 1;
    if (gen_arru8_0048f7e0[word & 0xff] != 0)
    {
      entry = gen_callee2_003238a0(object, (u32)following[1], (s32)((s8)gen_arru8_0048f7e0[word & 0xff]));
      cursor = following + 2;
      if (entry == 0)
      {
        return 0;
      }
    }
  }
  return 0;
}
