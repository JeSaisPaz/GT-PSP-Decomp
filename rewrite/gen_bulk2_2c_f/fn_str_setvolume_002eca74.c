/* GT PSP EBOOT 0x002eca74 - leaf helper */
#include "gen_bulk2_2c_f.h"

void fn_str_setvolume_002eca74(float fvalue, float fvalue2, u32 value3)
{
  GenObj_2c_f_002eca74_tmp *entry;
  s32 state;
  float fvalue3;
  float fvalue4;
  entry = gen_callee_002ebd90(value3, gen_str_0048e358);
  if ((entry != 0) && ((state = gen_callee_002ebcf0(entry), state != 0)))
  {
    fvalue4 = gen_data_004b2164;
    if ((fvalue < gen_data_004b2164) && ((fvalue4 = 0.0f, (0.0f <= fvalue) && ((fvalue4 = gen_data_004b2164, fvalue < gen_data_004b2164)))))
    {
      fvalue4 = fvalue;
    }
    fvalue3 = gen_data_004b2164;
    if (((fvalue2 < gen_data_004b2164) && ((fvalue3 = 0.0f, 0.0f <= fvalue2))) && ((fvalue3 = gen_data_004b2164, fvalue2 < gen_data_004b2164)))
    {
      fvalue3 = fvalue2;
    }
    fvalue4 = fvalue4 * gen_data_004b2168;
    entry->f_16 = (s16) ((s32) (fvalue3 * gen_data_004b2168));
    entry->f_14 = (s16) ((s32) fvalue4);
    gen_callee_002ebd48(entry);
  }
  return;
}
