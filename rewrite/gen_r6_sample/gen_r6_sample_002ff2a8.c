/* GT PSP EBOOT 0x002ff2a8 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r6_sample_002ff2a8(GenObj_r6_sample_arg0_b92b5f *value, void *value2, void *value3, float *object4, float *object5)
{
  GenFrame_002ff2a8 frame;
  void *handle;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  GT_STORE_P(frame.f_40[0] , ((void *) value) + 0xe0);
  fvalue4 = 0.0f;
  fvalue5 = 1.0f;
  value = ((void *) (((void *) value) + (((value->f_1fc & 0xffff) >> 0xc) * 0x10))) + 0xe0;
  if (value != GT_LOAD_P(void, frame.f_40[0]))
  {
    fvalue3 = 0.0f;
    do
    {
      handle = gen_callee_00441d84(frame.f_40);
      fvalue = (float) gen_callee3_00442364(handle, value2);
      handle = gen_callee_00441d7c(frame.f_40);
      fvalue2 = (float) gen_callee_003b7ec4(handle, value3);
      if (fvalue2 == fvalue3)
      {
        if (fvalue3 <= fvalue)
        {
          return 0;
        }
      }
      else
      {
        fvalue = (-fvalue) / fvalue2;
        if (fvalue2 < fvalue3)
        {
          if (fvalue4 < fvalue)
          {
            fvalue4 = fvalue;
          }
        }
        else
          if (fvalue < fvalue5)
        {
          fvalue5 = fvalue;
        }
        if (fvalue5 <= fvalue4)
        {
          return 0;
        }
      }
      GT_STORE_P(frame.f_40[0] , GT_LOAD_P(void, frame.f_40[0]) + 0x10);
    }
    while (value != GT_LOAD_P(void, frame.f_40[0]));
  }
  if (object4 != 0)
  {
    *object4 = fvalue4;
  }
  if (object5 != 0)
  {
    *object5 = fvalue5;
  }
  return 1;
}
