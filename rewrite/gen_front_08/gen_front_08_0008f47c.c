/* GT PSP EBOOT 0x0008f47c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008f47c(float fvalue, float fvalue2, GenObj_front_08_arg2_0436fa *value3)
{
  value3->f_845c = fvalue;
  value3->f_8448 = 1;
  value3->f_844c = GenSubF(fvalue, fvalue2);
  return;
}
