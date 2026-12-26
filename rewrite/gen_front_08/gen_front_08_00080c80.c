/* GT PSP EBOOT 0x00080c80 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00080c80(float fvalue, GenObj_front_08_arg1_2bf63f *value2)
{
  u32 *handle;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  fvalue3 = value2->f_160;
  fvalue2 = GenAddF(value2->f_15c, fvalue);
  value2->f_15c = fvalue2;
  fvalue4 = (float) gen_callee_7d83b7_0036328c(fvalue2, fvalue3);
  value2->f_15c = fvalue4;
  handle = GT_LOAD_P(void, value2->f_44);
  value2->f_168 = fvalue;
  value2->f_164 = GenMulF(fvalue4, GenDivF(1.0f, fvalue3));
  if (handle == 0)
  {
    return;
  }
  value2->f_16c = value2->f_16c + ((s32) GenMulF(fvalue, 1000.0f));
  gen_callee_ef0131_002f4214(*handle, handle, value2);
  return;
}
