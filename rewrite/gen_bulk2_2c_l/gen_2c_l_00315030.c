/* GT PSP EBOOT 0x00315030 - leaf helper */
#include "gen_bulk2_2c_l.h"

GenObj_2c_l_00315030_tmp4 *gen_2c_l_00315030(void *value)
{
  void *cursor;
  u32 offset;
  u32 offset2;
  GenObj_2c_l_00315030_tmp4 *entry;
  cursor = gen_callee_00314fa8(value);
  entry = GT_LOAD_P(void, gen_ptr_005648fc);
  if (cursor == 0)
  {
    offset = gen_callee_00331f60(value);
    if (entry != 0)
    {
      do
      {
        cursor = GT_LOAD_P(void, entry->f_8);
        offset2 = gen_callee_00331f60(cursor);
        if (offset <= offset2)
        {
          if (offset == offset2)
          {
            cursor = gen_callee2_00331fd8(cursor, value);
          }
          else
          {
            if ((*((s8 *) ((cursor + ((s32) (offset2 - offset))) + (-1)))) != ':')
              goto label_1;
            cursor = gen_callee2_00331fd8((cursor + offset2) - offset, value);
          }
          if (cursor == 0)
          {
            if (entry != 0)
            {
              return entry;
            }
            break;
          }
        }
        label_1:
        if (entry == 0)
        {
          entry = 0;
        }
        else
        {
          entry = GT_LOAD_P(GenObj_2c_l_00315030_tmp4, entry->f_4);
        }

      }
      while (entry != 0);
    }
    cursor = 0;
  }
  return cursor;
}
