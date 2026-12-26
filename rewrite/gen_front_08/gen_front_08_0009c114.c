/* GT PSP EBOOT 0x0009c114 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009c114(GenObj_front_08_arg0_5b4ee7 *value, s32 value2)
{
  return GenAddF(GenMulF(value->f_10, *((float *) (((void *) (((void *) GT_LOAD_P(void, value->f_8)) + (value2 * 4))) + 0x4e8))), GenMulF(value->f_14, *((float *) (((void *) (((void *) GT_LOAD_P(void, value->f_c)) + (value2 * 4))) + 0x4e8))));
}
