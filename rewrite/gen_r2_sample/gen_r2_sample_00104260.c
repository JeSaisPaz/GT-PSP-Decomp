/* GT PSP EBOOT 0x00104260 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r2_sample_00104260(GenObj_r2_sample_arg1_ad257c *object, GenObj_r2_sample_arg1_ad257c *object2, float *object3, float *object4)
{
  s32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  fvalue5 = 3.4028235e+38f;
  fvalue6 = -3.4028235e+38f;
  offset = 0;
  do
  {
    fvalue3 = object2->f_c;
    fvalue = object2->f_0;
    if (GenAbsF(fvalue3) < 1e-05f)
    {
      fvalue4 = object->f_0;
      if (fvalue < fvalue4)
      {
        return 0;
      }
      fvalue2 = object->f_c;
      if (fvalue2 < fvalue)
      {
        return 0;
      }
    }
    else
    {
      fvalue4 = object->f_0;
      fvalue2 = object->f_c;
    }
    fvalue2 = (fvalue2 - fvalue) / fvalue3;
    fvalue3 = (fvalue4 - fvalue) / fvalue3;
    fvalue = fvalue3;
    if (fvalue2 < fvalue3)
    {
      fvalue = fvalue2;
      fvalue2 = fvalue3;
    }
    if (fvalue6 < fvalue)
    {
      fvalue6 = fvalue;
    }
    if (fvalue2 < fvalue5)
    {
      fvalue5 = fvalue2;
    }
    object2 = ((void *) object2) + 4;
    if (fvalue5 < fvalue6)
    {
      return 0;
    }
    offset = offset + 1;
    object = ((void *) object) + 4;
    if (offset == 3)
    {
      *object3 = fvalue6;
      *object4 = fvalue5;
      return 1;
    }
  }
  while (1);
}
