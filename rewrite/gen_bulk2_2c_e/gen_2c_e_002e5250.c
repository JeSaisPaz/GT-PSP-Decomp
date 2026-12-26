/* GT PSP EBOOT 0x002e5250 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e5250(float fvalue)
{
  u32 word;
  GenObj_2c_e_002e5250_tmp2 *entry;
  GenObj_2c_e_002e5250_tmp3 *entry2;
  float fvalue2;
  float fvalue3;
  entry2 = 0;
  if ((-1) < (*((s32 *) (GT_LOAD_P(void, gen_ptr_0053c980) + 8))))
  {
    entry2 = GT_LOAD_P(void, gen_ptr_0053c980);
  }
  if (entry2 != 0)
  {
    fvalue3 = gen_data_004b2150;
    do
    {
      word = entry2->f_c;
      entry2->f_c = word & 0xfffffe9f;
      if ((word & 4) == 0)
      {
        fvalue2 = fvalue;
        if ((GT_LOAD_P(GenObj_2c_e_GenObjNest_002e5250_1, entry2->f_10)->f_72 & 0x400) != 0)
        {
          fvalue2 = fvalue * (((float) ((s32) GT_LOAD_P(GenObj_2c_e_GenObjNest_002e5250_1, entry2->f_10)->f_84)) * fvalue3);
        }
        gen_callee_002e4fac(fvalue2, (void *) entry2);
        entry = GT_LOAD_P(GenObj_2c_e_002e5250_tmp2, entry2->f_1c);
        entry2->f_98 = 0;
        entry2->f_9c = 0;
        if (entry->f_8 < 0)
        {
          entry = 0;
        }
        if (entry == 0)
        {
          entry2->f_c = entry2->f_c & 0xfffffffd;
        }
        entry2 = GT_LOAD_P(GenObj_2c_e_002e5250_tmp3, entry2->f_4);
      }
      else
      {
        gen_callee_002e51cc(fvalue, entry2);
        entry2 = GT_LOAD_P(GenObj_2c_e_002e5250_tmp3, entry2->f_4);
      }
      if (entry2->f_8 < 0)
      {
        entry2 = 0;
      }
    }
    while (entry2 != 0);
  }
  return;
}
