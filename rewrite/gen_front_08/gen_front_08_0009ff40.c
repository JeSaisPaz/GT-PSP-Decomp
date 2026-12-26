/* GT PSP EBOOT 0x0009ff40 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009ff40(GenObj_front_08_arg0_6216ce *value, u32 value2)
{
  GenObj_front_08_0009ff40_tmp *entry;
  float fvalue;
  fvalue = GenBitsF32((u32) 0);
  if (value->f_18 != 0)
  {
    entry = gen_callee_c7bf37_00151300(value->f_18, value2);
    fvalue = GenBitsF32((u32) entry->f_3c);
  }
  return fvalue;
}
