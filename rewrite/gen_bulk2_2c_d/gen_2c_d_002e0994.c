/* GT PSP EBOOT 0x002e0994 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 gen_2c_d_002e0994(GenObj_2c_d_arg0_31ae3a *value, u32 value2)
{
  s16 state;
  u32 result;
  GenObj_2c_d_002e0994_tmp2 *entry;
  GenObj_2c_d_002e0994_tmp3 *entry2;
  state = GT_LOAD_P(GenObj_2c_d_GenObjNest_002e0994_2, GT_LOAD_P(GenObj_2c_d_GenObjNest_002e0994_1, value->f_10)->f_10)->f_12;
  entry = GT_LOAD_P(void, gen_ptr_0053c938);
  if ((*((s32 *) (GT_LOAD_P(void, gen_ptr_0053c938) + 8))) < 0)
  {
    entry = 0;
  }
  do
  {
    if (entry == 0)
    {
      return 0;
    }
    if (GT_LOAD_P(GenObj_2c_d_GenObjNest_002e0994_2, entry->f_10)->f_12 == state)
    {
      entry2 = 0;
      if ((-1) < GT_LOAD_P(GenObj_2c_d_002e0994_tmp3, entry->f_18)->f_8)
      {
        entry2 = GT_LOAD_P(GenObj_2c_d_002e0994_tmp3, entry->f_18);
      }
      if (entry2 == 0)
      {
        entry = GT_LOAD_P(GenObj_2c_d_002e0994_tmp2, entry->f_4);
      }
      else
      {
        do
        {
          result = gen_callee_002e4684((s32) entry2->f_1a, value2);
          if ((result & 1) != 0)
          {
            return 1;
          }
          entry2 = GT_LOAD_P(GenObj_2c_d_002e0994_tmp3, entry2->f_4);
          if (entry2->f_8 < 0)
          {
            entry2 = 0;
          }
        }
        while (entry2 != 0);
        entry = GT_LOAD_P(GenObj_2c_d_002e0994_tmp2, entry->f_4);
      }
    }
    else
    {
      entry = GT_LOAD_P(GenObj_2c_d_002e0994_tmp2, entry->f_4);
    }
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
  }
  while (1);
}
