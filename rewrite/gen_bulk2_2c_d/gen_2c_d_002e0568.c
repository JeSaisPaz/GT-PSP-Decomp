/* GT PSP EBOOT 0x002e0568 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002e0568(GenObj_2c_d_arg0_fd2001 *value, void *value2)
{
  s16 state;
  GenObj_2c_d_002e0568_tmp *entry;
  GenObj_2c_d_002e0568_tmp2 *entry2;
  entry = 0;
  if ((-1) < (*((s32 *) (GT_LOAD_P(void, gen_ptr_0053c938) + 8))))
  {
    entry = GT_LOAD_P(void, gen_ptr_0053c938);
  }
  state = GT_LOAD_P(GenObj_2c_d_GenObjNest_002e0568_2, GT_LOAD_P(GenObj_2c_d_GenObjNest_002e0568_1, value->f_10)->f_10)->f_12;
  while (entry != 0)
  {
    if (GT_LOAD_P(GenObj_2c_d_GenObjNest_002e0568_2, entry->f_10)->f_12 == state)
    {
      entry2 = 0;
      if ((-1) < GT_LOAD_P(GenObj_2c_d_002e0568_tmp2, entry->f_18)->f_8)
      {
        entry2 = GT_LOAD_P(GenObj_2c_d_002e0568_tmp2, entry->f_18);
      }
      if (entry2 == 0)
      {
        entry = GT_LOAD_P(GenObj_2c_d_002e0568_tmp, entry->f_4);
      }
      else
      {
        do
        {
          gen_callee_002e45e8((s32) entry2->f_1a, value2);
          entry2 = GT_LOAD_P(GenObj_2c_d_002e0568_tmp2, entry2->f_4);
          if (entry2->f_8 < 0)
          {
            entry2 = 0;
          }
        }
        while (entry2 != 0);
        entry = GT_LOAD_P(GenObj_2c_d_002e0568_tmp, entry->f_4);
      }
    }
    else
    {
      entry = GT_LOAD_P(GenObj_2c_d_002e0568_tmp, entry->f_4);
    }
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
  }

  return;
}
