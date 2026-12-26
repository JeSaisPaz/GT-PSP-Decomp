/* GT PSP EBOOT 0x0009bd48 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009bd48(GenObj_front_08_arg0_155f71 *value)
{
  return (GT_LOAD_P(GenObj_front_08_GenObjNest_0009bd48_1, value->f_8)->f_48 & 0xf) >> 3;
}
