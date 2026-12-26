/* GT PSP EBOOT 0x002ff170 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_2c_retry_002ff170(GenObj_2c_retry_arg0_b92b5f *value, void *value2, void *value3, float *object4)
{
  GenFrame_002ff170 frame;
  void *handle;
  s32 offset;
  s32 word;
  float fvalue;
  float fvalue2;
  float fvalue3;
  GT_STORE_P(frame.f_40[0] , ((void *) value) + 0xe0);
  word = -1;
  fvalue3 = -3.4028235e+38f;
  value = ((void *) (((void *) value) + (((value->f_1fc & 0xffff) >> 0xc) * 0x10))) + 0xe0;
  if (value != GT_LOAD_P(void, frame.f_40[0]))
  {
    offset = 0;
    word = -1;
    fvalue3 = -3.4028235e+38f;
    do
    {
      handle = gen_callee_6e091f_00441d84(frame.f_40);
      fvalue = (float) gen_callee_9f1529_00442364(handle, value3);
      if (0.0f < fvalue)
      {
        return -1;
      }
      handle = gen_callee_86e7c7_00441d7c(frame.f_40);
      fvalue2 = (float) gen_callee_90cfa6_003b7ec4(value2, handle);
      GT_STORE_P(frame.f_40[0] , GT_LOAD_P(void, frame.f_40[0]) + 0x10);
      if ((0.0f < fvalue2) && (fvalue3 < fvalue))
      {
        word = offset;
        fvalue3 = fvalue;
      }
      offset = offset + 1;
    }
    while (value != GT_LOAD_P(void, frame.f_40[0]));
  }
  if (object4 != 0)
  {
    *object4 = GenNegF(fvalue3);
  }
  return word;
}
