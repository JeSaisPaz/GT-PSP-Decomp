/* GT PSP EBOOT 0x003021d8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_2c_retry_003021d8(float fvalue, float fvalue2, float fvalue3, void *value4, s32 value5, s32 value6)
{
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  fvalue5 = (float) gen_callee_2bc7a1_003b7ec4(value4, value5 + 0x38);
  fvalue6 = (float) gen_callee_2bc7a1_003b7ec4(((void *) value4) + 0xc, value5 + 0x50);
  fvalue7 = (float) gen_callee_2bc7a1_003b7ec4(((void *) value4) + 0x18, value6 + 0x38);
  fvalue8 = (float) gen_callee_2bc7a1_003b7ec4(((void *) value4) + 0x24, value6 + 0x50);
  fvalue4 = GenNegF(fvalue2);
  if (fvalue4 <= fvalue3)
  {
    fvalue4 = fvalue3;
  }
  if (fvalue2 <= fvalue4)
  {
    fvalue4 = fvalue2;
  }
  return GenSubF(GenAddF(GenAddF(fvalue5, fvalue6), GenAddF(fvalue7, fvalue8)), GenMulF(fvalue4, fvalue));
}
