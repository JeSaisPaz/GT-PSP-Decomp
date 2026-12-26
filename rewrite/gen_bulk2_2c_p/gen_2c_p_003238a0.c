/* GT PSP EBOOT 0x003238a0 - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_003238a0(GenObj_2c_p_arg0_9ce99e *value, u32 value2, s8 value3)
{
  s8 offset;
  u8 offset2;
  u32 word;
  u8 *handle;
  u32 word2;
  u8 word3;
  GenObj_2c_p_003238a0_ptr2 *entry;
  u32 state;
  u8 *handle2;
  state = (u32) value3;
  word = 1;
  if (state != 0)
  {
    entry = GT_LOAD_P(GenObj_2c_p_003238a0_ptr2, value->f_80);
    offset = value->f_84;
    handle2 = GT_LOAD_P(void, value->f_78);
    word2 = (((1 << (state & 0x1f)) - 1U) & value2) << (((s32) offset) & 0x1fU);
    if (((void *) entry) != handle2)
    {
      entry->f_0 = ((((s8) (1 << (((s32) offset) & 0x1fU))) - 1U) & entry->f_0) | ((u8) word2);
      if (((s32) state) <= ((s32) ((s8) ('\b' - offset))))
      {
        handle = ((u8 *) entry) + (((s32) ((s8) (value3 + offset))) >> 3);
        word3 = (value3 + offset) & 7;
        label_1:
        value->f_84_u8 = word3;

        GT_STORE_P(value->f_80 , (void *) handle);
        return 1;
      }
      offset2 = value3 - ('\b' - offset);
      word3 = offset2 & 7;
      while (1)
      {
        handle = &entry->f_1;
        offset2 = offset2 - 8;
        if (handle2 < handle)
          break;
        entry->f_1 = (u8) (word2 >> 8);
        if (((s8) offset2) < '\x01')
        {
          if ((offset2 == 0) && ((handle = ((void *) entry) + 2, handle2 < handle)))
          {
            return 0;
          }
          goto label_1;
        }
        word2 = word2 >> 8;
        entry = (void *) handle;
      }

    }
    word = 0;
  }
  return word;
}
