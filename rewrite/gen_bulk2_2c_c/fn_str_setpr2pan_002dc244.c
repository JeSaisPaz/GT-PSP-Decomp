/* GT PSP EBOOT 0x002dc244 - leaf helper */
#include "gen_bulk2_2c_c.h"

void fn_str_setpr2pan_002dc244(float fvalue, u32 value2)
{
  GenObj_2c_c_002dc244_tmp *entry;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  entry = gen_callee_002d9cd4(value2, gen_str_0048d158);
  if (entry != 0)
  {
    if (fvalue < 0.0f)
    {
      if (fvalue < 0.0f)
      {
        fvalue = -fvalue;
      }
      fvalue = gen_data_004b2084 - (fvalue - ((float) ((s32) fvalue)));
    }
    else
    {
      fvalue = fvalue - ((float) ((s32) fvalue));
    }
    fvalue4 = entry->f_38;
    fvalue = fvalue * gen_data_004b2088;
    fvalue3 = fvalue + gen_data_004b2088;
    if (fvalue4 < 0.0f)
    {
      fvalue2 = fvalue4;
      if (fvalue4 < 0.0f)
      {
        fvalue2 = -fvalue4;
      }
      fvalue2 = gen_data_004b2084 - (fvalue2 - ((float) ((s32) fvalue2)));
    }
    else
    {
      fvalue2 = fvalue4 - ((float) ((s32) fvalue4));
    }
    if (fvalue3 < 0.0f)
    {
      if (fvalue3 < 0.0f)
      {
        fvalue3 = -fvalue3;
      }
      fvalue3 = gen_data_004b2084 - (fvalue3 - ((float) ((s32) fvalue3)));
    }
    else
    {
      fvalue3 = fvalue3 - ((float) ((s32) fvalue3));
    }
    fvalue2 = fvalue2 - fvalue3;
    if (fvalue2 < 0.0f)
    {
      fvalue2 = -fvalue2;
    }
    if (gen_data_004b2088 < fvalue2)
    {
      fvalue2 = gen_data_004b2084 - fvalue2;
    }
    if (fvalue4 < 0.0f)
    {
      if (fvalue4 < 0.0f)
      {
        fvalue4 = -fvalue4;
      }
      fvalue4 = gen_data_004b2084 - (fvalue4 - ((float) ((s32) fvalue4)));
    }
    else
    {
      fvalue4 = fvalue4 - ((float) ((s32) fvalue4));
    }
    if (fvalue < 0.0f)
    {
      fvalue3 = fvalue;
      if (fvalue < 0.0f)
      {
        fvalue3 = -fvalue;
      }
      fvalue3 = gen_data_004b2084 - (fvalue3 - ((float) ((s32) fvalue3)));
    }
    else
    {
      fvalue3 = fvalue - ((float) ((s32) fvalue));
    }
    fvalue4 = fvalue4 - fvalue3;
    if (fvalue4 < 0.0f)
    {
      fvalue4 = -fvalue4;
    }
    if (gen_data_004b2088 < fvalue4)
    {
      fvalue4 = gen_data_004b2084 - fvalue4;
    }
    if (fvalue2 < fvalue4)
    {
      fvalue = fvalue + gen_data_004b2088;
    }
    gen_callee2_002d4cb0(((void *) entry) + 0x3c, 5, (s32) ((fvalue * gen_data_004b208c) + (fvalue * gen_data_004b208c)));
    entry->f_38 = fvalue;
  }
  return;
}
