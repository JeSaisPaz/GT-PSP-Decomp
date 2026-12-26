/* GT PSP EBOOT 0x0009bfcc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009bfcc(GenObj_front_08_arg0_4f3ab8 *value)
{
  return (GT_LOAD_P(GenObj_front_08_GenObjNest_0009bfcc_1, value->f_8)->f_abc & 0x1fffffff) >> 0x1a;
}
