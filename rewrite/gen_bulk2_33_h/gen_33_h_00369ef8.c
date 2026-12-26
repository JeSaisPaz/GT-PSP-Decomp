/* GT PSP EBOOT 0x00369ef8 - leaf helper */
#include "gen_bulk2_33_h.h"

float gen_33_h_00369ef8(float fvalue, float fvalue2, s32 value3)
{
  float fvalue3;
  float fvalue4;
  float fvalue5;
  if ((0x31ffffff < ((gt_fpu_bits(fvalue) & 0x7fffffffu))) || (((s32) fvalue) != 0))
  {
    fvalue4 = fvalue * fvalue;
    fvalue5 = fvalue * fvalue4;
    fvalue3 = (fvalue4 * ((fvalue4 * ((fvalue4 * ((fvalue4 * gen_data_004b2504) - gen_data_004b2508)) + gen_data_004b250c)) - gen_data_004b2510)) + gen_data_004b2514;
    if (value3 == 0)
    {
      return fvalue + (fvalue5 * ((fvalue4 * fvalue3) - gen_data_004b2518));
    }
    fvalue = fvalue - (((fvalue4 * ((fvalue2 * gen_data_004b251c) - (fvalue5 * fvalue3))) - fvalue2) + (fvalue5 * gen_data_004b2518));
  }
  return fvalue;
}
