/* GT PSP EBOOT 0x0008f6f8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s8 *gen_front_08_0008f6f8(GenObj_front_08_arg0_2c45c1 *object, s32 value2)
{
  return ((void *) (((void *) (((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_0008f6f8_1, object->f_0)) + (value2 * 1000))) + (GT_LOAD_P(GenObj_front_08_GenObjNest_0008f6f8_1, object->f_0)->f_0 * 0x14c))) + 0x38;
}
