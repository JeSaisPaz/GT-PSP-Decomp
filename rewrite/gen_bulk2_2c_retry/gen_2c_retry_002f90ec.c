/* GT PSP EBOOT 0x002f90ec - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002f90ec(float fvalue, float fvalue2, float fvalue3, float fvalue4, float fvalue5, float fvalue6, s8 *object7, u32 value8, u32 value9, u32 value10, u32 value11)
{
  s8 word;
  u32 result;
  float fvalue7;
  float fvalue8;
  fvalue7 = GenMulF(fvalue3, fvalue5);
  fvalue8 = GenMulF(fvalue4, fvalue6);
  if ((fvalue == 0.0f) && ((word = '\x01', fvalue2 == 0.0f)))
  {
    if ((fvalue3 != 1.0f) || (fvalue4 != 1.0f))
      goto label_1;
    word = '\0';
    if ((fvalue5 == 1.0f) && (fvalue6 == 1.0f))
    {
      value8 = 0;
      goto label_1;
    }
  }
  word = '\x01';
  label_1:
  *object7 = word;

  gen_callee_1999dc_002f8e94(((void *) object7) + 4, value8);
  result = 0;
  if ((*object7) != '\0')
  {
    result = value9;
  }
  gen_callee_1999dc_002f8e94(((void *) object7) + 0x20, result);
  result = 0;
  if ((*object7) != '\0')
  {
    result = value10;
  }
  gen_callee_1999dc_002f8e94(((void *) object7) + 0x3c, result);
  result = 0;
  if ((*object7) != '\0')
  {
    result = value11;
  }
  gen_callee_1999dc_002f8e94(((void *) object7) + 0x58, result);
  gen_callee_2d8bbc_002f8ed4(fvalue, fvalue2, fvalue3, fvalue4, ((void *) object7) + 4);
  gen_callee_2d8bbc_002f8ed4(fvalue, fvalue2, fvalue3, fvalue4, ((void *) object7) + 0x20);
  gen_callee_96e813_002f8f50(fvalue7, fvalue8, ((void *) object7) + 0x3c);
  gen_callee_96e813_002f8f50(fvalue7, fvalue8, ((void *) object7) + 0x58);
  return;
}
