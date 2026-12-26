/* GT PSP EBOOT 0x0009bdb4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009bdb4(GenObj_front_08_arg0_69ba10 *value)
{
  return (GT_LOAD_P(GenObj_front_08_GenObjNest_0009bdb4_1, value->f_c)->f_abc & 0x3ffffff) >> 0x16;
}
