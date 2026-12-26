/* GT PSP EBOOT 0x0009bd58 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009bd58(GenObj_front_08_arg0_13894e *value)
{
  return (GT_LOAD_P(GenObj_front_08_GenObjNest_0009bd58_1, value->f_8)->f_48 & 0x1f) >> 4;
}
