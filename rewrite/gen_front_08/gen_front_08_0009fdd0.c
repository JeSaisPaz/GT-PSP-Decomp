/* GT PSP EBOOT 0x0009fdd0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009fdd0(void *object1)
{
  GenObj_front_08_0009fdd0_tmp *entry;
  float fvalue;
  entry = gen_callee_cc9af3_0009fdb8(object1);
  fvalue = GenBitsF32((u32) 0x3f800000);
  if (entry != 0)
  {
    fvalue = GenBitsF32((u32) entry->f_1358);
  }
  return fvalue;
}
