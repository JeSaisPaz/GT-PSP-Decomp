/* GT PSP EBOOT 0x0009c284 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009c284(GenObj_front_08_arg0_ac2050 *value)
{
  return (GT_LOAD_P(GenObj_front_08_GenObjNest_0009c284_1, value->f_c)->f_ab8 & 0xfffffff) >> 0x1b;
}
