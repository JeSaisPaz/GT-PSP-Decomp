/* GT PSP EBOOT 0x002f3148 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f3148(GenObj_2c_g_arg0_5abf33 *value, GenObj_2c_g_arg1_2111a3 *value2)
{
  u32 word;
  GenObj_2c_g_002f3148_fval *entry;
  u32 word2;
  u32 *cursor;
  u32 *cursor2;
  s32 offset;
  s32 offset2;
  if (((u8) value->f_17) != '\0')
  {
    entry = (void *) ((u8 *) GT_LOAD_P(GenObj_2c_g_002f3148_fval, value->f_8) + (((u32) value->f_c) * 8));
    cursor2 = GT_LOAD_P(void, entry->f_4);
    cursor = GT_LOAD_P(void, value2->f_4);
    offset2 = (s32) ((value->f_10 / __builtin_fabsf(entry->f_0)) * 256.0f);
    if (value->f_2 != 0)
    {
      offset = 0;
      do
      {
        word2 = *cursor2;
        offset = offset + 1;
        cursor2 = cursor2 + 1;
        word = word2 & 0xff00ff;
        word2 = (word2 >> 8) & 0xff00ff;
        *cursor = (((offset2 * word2) + ((0x100 - offset2) * word2)) & 0xff00ff00) | ((((offset2 * word) + ((0x100 - offset2) * word)) >> 8) & 0xff00ff);
        cursor = cursor + 1;
      }
      while (offset < ((s32) ((u32) value->f_2_u16)));
    }
    value->f_17_u8 = 0;
  }
  return;
}
