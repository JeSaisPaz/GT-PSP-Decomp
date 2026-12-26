/* GT PSP EBOOT 0x002e030c - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002e030c(GenObj_2c_d_arg0_a98c0d *value, s32 value2, s32 value3, s32 value4)
{
  GenFrame_002e030c frame;
  s16 state;
  u8 word;
  GenObj_2c_d_002e030c_tmp *entry;
  GenObj_2c_d_002e030c_tmp2 *entry2;
  GenObj_2c_d_002e030c_tmp3 *entry3;
  entry2 = 0;
  if ((-1) < (*((s32 *) (GT_LOAD_P(void, gen_ptr_0053c938) + 8))))
  {
    entry2 = GT_LOAD_P(void, gen_ptr_0053c938);
  }
  state = GT_LOAD_P(GenObj_2c_d_GenObjNest_002e030c_1, value->f_24)->f_0;
  frame.f_40 = value3;
  do
  {
    if (entry2 == 0)
    {
      return;
    }
    entry = GT_LOAD_P(GenObj_2c_d_002e030c_tmp, entry2->f_10);
    word = 0;
    if ((entry == 0) || (entry->f_12 != state))
    {
      label_1:
      entry = GT_LOAD_P(GenObj_2c_d_002e030c_tmp, entry2->f_18);

    }
    else
    {
      if (entry->f_14 == value2)
      {
        word = entry->f_18 == frame.f_40;
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_2c_d_002e030c_tmp, entry2->f_18);
    }
    entry3 = 0;
    if ((-1) < entry->f_8)
    {
      entry3 = (void *) entry;
    }
    if (entry3 == 0)
    {
      entry2 = GT_LOAD_P(GenObj_2c_d_002e030c_tmp2, entry2->f_4);
    }
    else
    {
      do
      {
        if (word)
        {
          label_2:
          if (value4 == 1)
          {
            frame.f_80[0] = 8;
            label_3:
            gen_callee2_002e45e8((s32) entry3->f_1a, frame.f_80);

            entry3->f_55 = 1;
          }
          else
            if (value4 < 2)
          {
            if (value4 == 0)
            {
              frame.f_80[0] = 0xb;
              goto label_3;
            }
            entry3->f_55 = 1;
          }
          else
          {
            entry3->f_55 = 1;
          }

          label_4:
          entry3 = GT_LOAD_P(GenObj_2c_d_002e030c_tmp3, entry3->f_4);

        }
        else
        {
          if (entry3->f_18 != state)
            goto label_4;
          if (entry3->f_1e == value2)
          {
            if (entry3->f_20 == frame.f_40)
              goto label_2;
            entry3 = GT_LOAD_P(GenObj_2c_d_002e030c_tmp3, entry3->f_4);
          }
          else
          {
            entry3 = GT_LOAD_P(GenObj_2c_d_002e030c_tmp3, entry3->f_4);
          }
        }
        if (entry3->f_8 < 0)
        {
          entry3 = 0;
        }
      }
      while (entry3 != 0);
      entry2 = GT_LOAD_P(GenObj_2c_d_002e030c_tmp2, entry2->f_4);
    }
    if (entry2->f_8 < 0)
    {
      entry2 = 0;
    }
  }
  while (1);
}
