/* GT PSP EBOOT 0x0009c3b0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009c3b0(GenObj_front_08_arg0_46b6b0 *value)
{
  return (GT_LOAD_P(GenObj_front_08_GenObjNest_0009c3b0_1, value->f_8)->f_abc & 7) >> 2;
}
