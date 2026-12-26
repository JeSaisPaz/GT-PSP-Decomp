/* GT PSP EBOOT 0x003020e8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_2c_retry_003020e8(float fvalue, float fvalue2, void *value3, GenObj_2c_retry_arg3_5af9fe *value4, s32 value5, s32 value6)
{
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  fvalue4 = (float) gen_callee_2bc7a1_003b7ec4(value3, value5 + 0x38);
  fvalue5 = (float) gen_callee_2bc7a1_003b7ec4(((void *) value3) + 0xc, value5 + 0x50);
  fvalue6 = (float) gen_callee_2bc7a1_003b7ec4(((void *) value3) + 0x18, value6 + 0x38);
  fvalue7 = (float) gen_callee_2bc7a1_003b7ec4(((void *) value3) + 0x24, value6 + 0x50);
  fvalue3 = value4->f_30;
  fvalue8 = GenAddF(GenAddF(fvalue4, fvalue5), GenAddF(fvalue6, fvalue7));
  if (fvalue2 <= fvalue3)
  {
    fvalue3 = fvalue2;
  }
  fvalue5 = GenMulF(fvalue8, value4->f_2c);
  if (GenMulF(GenNegF(fvalue3), fvalue) <= fvalue5)
  {
    fvalue5 = GenMulF(GenNegF(fvalue3), fvalue);
  }
  return GenAddF(fvalue5, fvalue8);
}
