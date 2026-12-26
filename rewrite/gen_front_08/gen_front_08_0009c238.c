/* GT PSP EBOOT 0x0009c238 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009c238(GenObj_front_08_arg0_15a072 *value)
{
  return (GT_LOAD_P(GenObj_front_08_GenObjNest_0009c238_1, value->f_c)->f_ab8 & 0x3fff) >> 10;
}
