/* GT PSP EBOOT 0x00234be0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_save_23_00234be0(GenObj_save_23_arg0_bbcd15 *value)
{
  float fvalue;
  float fvalue2;
  fvalue2 = value->f_14;
  fvalue = 1.0f;
  if (!((value->f_18) <= (fvalue2)))
  {
    fvalue = GenDivF(GenSubF(GenAddF(value->f_20, value->f_1c), fvalue2), GenSubF(value->f_18, fvalue2));
  }
  return fvalue;
}
