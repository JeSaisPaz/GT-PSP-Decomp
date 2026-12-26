/* GT PSP EBOOT 0x0009c2e4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009c2e4(GenObj_front_08_arg0_4941d9 *value)
{
  return (GT_LOAD_P(GenObj_front_08_GenObjNest_0009c2e4_1, value->f_c)->f_abc & 3) >> 1;
}
