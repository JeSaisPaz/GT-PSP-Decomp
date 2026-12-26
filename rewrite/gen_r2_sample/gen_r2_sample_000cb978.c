/* GT PSP EBOOT 0x000cb978 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 gen_r2_sample_000cb978(GenObj_r2_sample_GenObjNest_000cb978_1 *value)
{
  s32 word;
  float fvalue;
  word = 0;
  if (value->f_64 <= value->f_c0)
  {
    word = value->f_b8;
    fvalue = (float) gen_callee_000cb8b0(value);
    word = (s32) (((float) word) * fvalue);
  }
  return word;
}
