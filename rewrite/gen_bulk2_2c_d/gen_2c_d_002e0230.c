/* GT PSP EBOOT 0x002e0230 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002e0230(GenObj_2c_d_arg0_6774b2 *value, s32 value2, s32 value3)
{
  s16 state;
  u8 word;
  GenObj_2c_d_002e0230_tmp *entry;
  GenObj_2c_d_002e0230_tmp2 *entry2;
  GenObj_2c_d_002e0230_tmp3 *entry3;
  entry2 = 0;
  if ((-1) < (*((s32 *) (GT_LOAD_P(void, gen_ptr_0053c938) + 8))))
  {
    entry2 = GT_LOAD_P(void, gen_ptr_0053c938);
  }
  state = GT_LOAD_P(GenObj_2c_d_GenObjNest_002e0230_1, value->f_24)->f_0;
  do
  {
    if (entry2 == 0)
    {
      return;
    }
    entry = GT_LOAD_P(GenObj_2c_d_002e0230_tmp, entry2->f_10);
    word = 0;
    if ((entry == 0) || (entry->f_12 != state))
    {
      label_1:
      entry = GT_LOAD_P(GenObj_2c_d_002e0230_tmp, entry2->f_18);

    }
    else
    {
      if (entry->f_14 == value2)
      {
        word = entry->f_18 == value3;
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_2c_d_002e0230_tmp, entry2->f_18);
    }
    entry3 = 0;
    if ((-1) < entry->f_8)
    {
      entry3 = (void *) entry;
    }
    if (entry3 == 0)
    {
      entry2 = GT_LOAD_P(GenObj_2c_d_002e0230_tmp2, entry2->f_4);
    }
    else
    {
      do
      {
        if (word)
        {
          entry3->f_5a = 1;
          label_2:
          entry3 = GT_LOAD_P(GenObj_2c_d_002e0230_tmp3, entry3->f_4);

        }
        else
        {
          if (entry3->f_18 != state)
            goto label_2;
          if (entry3->f_1e == value2)
          {
            if (entry3->f_20 == value3)
            {
              entry3->f_5a = 1;
              goto label_2;
            }
            entry3 = GT_LOAD_P(GenObj_2c_d_002e0230_tmp3, entry3->f_4);
          }
          else
          {
            entry3 = GT_LOAD_P(GenObj_2c_d_002e0230_tmp3, entry3->f_4);
          }
        }
        if (entry3->f_8 < 0)
        {
          entry3 = 0;
        }
      }
      while (entry3 != 0);
      entry2 = GT_LOAD_P(GenObj_2c_d_002e0230_tmp2, entry2->f_4);
    }
    if (entry2->f_8 < 0)
    {
      entry2 = 0;
    }
  }
  while (1);
}
