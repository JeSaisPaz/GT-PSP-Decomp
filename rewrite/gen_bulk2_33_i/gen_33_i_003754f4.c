/* GT PSP EBOOT 0x003754f4 - leaf helper */
#include "gen_bulk2_33_i.h"

u32 gen_33_i_003754f4(GenObj_33_i_arg0_65f9bd *object, GenFp_003754f4_object2 object2)
{
  u32 result;
  GenObj_33_i_003754f4_tmp2 *entry;
  s32 offset;
  s32 offset2;
  GenObj_33_i_003754f4_ptr *entry2;
  u32 word;
  if (GT_LOAD_P(void, gen_ptr_004dce60) == object)
  {
    word = 0;
  }
  else
  {
    entry2 = ((void *) object) + 0x25c;
    word = 0;
    if (entry2 != 0)
    {
      offset2 = object->f_260;
      do
      {
        if ((offset2 + (-1)) < 0)
        {
          label_1:
          entry2 = GT_LOAD_P(GenObj_33_i_003754f4_ptr, entry2->f_0);

        }
        else
        {
          offset = 0;
          entry = GT_LOAD_P(GenObj_33_i_003754f4_tmp2, entry2->f_8);
          do
          {
            while (1)
            {
              offset = offset + 1;
              if (entry->f_c == 0)
                break;
              result = (*object2)(entry);
              word = word | result;
              entry = ((void *) entry) + 0x5c;
              if (offset2 == offset)
                goto label_1;
            }

            entry = ((void *) entry) + 0x5c;
          }
          while (offset2 != offset);
          entry2 = GT_LOAD_P(GenObj_33_i_003754f4_ptr, entry2->f_0);
        }
        if (entry2 == 0)
          break;
        offset2 = entry2->f_4;
      }
      while (1);
    }
  }
  entry2 = ((void *) GT_LOAD_P(void, gen_ptr_004dce60)) + 0x25c;
  if (entry2 == 0)
  {
    return word;
  }
  offset2 = *((s32 *) (((void *) GT_LOAD_P(void, gen_ptr_004dce60)) + 0x260));
  do
  {
    if ((offset2 + (-1)) < 0)
    {
      label_2:
      entry2 = GT_LOAD_P(GenObj_33_i_003754f4_ptr, entry2->f_0);

    }
    else
    {
      offset = 0;
      entry = GT_LOAD_P(GenObj_33_i_003754f4_tmp2, entry2->f_8);
      do
      {
        while (1)
        {
          offset = offset + 1;
          if (entry->f_c == 0)
            break;
          result = (*object2)(entry);
          word = word | result;
          entry = ((void *) entry) + 0x5c;
          if (offset2 == offset)
            goto label_2;
        }

        entry = ((void *) entry) + 0x5c;
      }
      while (offset2 != offset);
      entry2 = GT_LOAD_P(GenObj_33_i_003754f4_ptr, entry2->f_0);
    }
    if (entry2 == 0)
    {
      return word;
    }
    offset2 = entry2->f_4;
  }
  while (1);
}
