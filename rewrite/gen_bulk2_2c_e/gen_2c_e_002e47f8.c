/* GT PSP EBOOT 0x002e47f8 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e47f8(float fvalue, GenObj_2c_e_arg1_0f1793 *value2, float *object3)
{
  float fvalue2;
  float fvalue3;
  s32 offset;
  float fvalue4;
  fvalue3 = gen_data_004b2144;
  fvalue2 = gen_data_004b2140;
  value2 = ((void *) value2) + 0x1a;
  offset = 3;
  do
  {
    offset = offset + (-1);
    if (value2->f_6 != 0)
    {
      fvalue4 = (*object3) + ((((fvalue * ((float) ((s32) value2->f_8))) * fvalue2) * fvalue3) / ((float) ((s32) value2->f_a)));
      *object3 = fvalue4 - ((float) ((s32) fvalue4));
    }
    value2 = ((void *) value2) + 0xc;
    object3 = object3 + 1;
  }
  while ((-1) < offset);
  return;
}
