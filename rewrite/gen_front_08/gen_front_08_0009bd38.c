/* GT PSP EBOOT 0x0009bd38 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009bd38(GenObj_front_08_arg0_20a9bf *value)
{
  return (GT_LOAD_P(GenObj_front_08_GenObjNest_0009bd38_1, value->f_8)->f_48 & 7) >> 2;
}
