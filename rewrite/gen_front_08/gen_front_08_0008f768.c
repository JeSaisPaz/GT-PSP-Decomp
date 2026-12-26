/* GT PSP EBOOT 0x0008f768 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s8 *gen_front_08_0008f768(GenObj_front_08_arg0_32894c *object)
{
  return ((void *) (((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_0008f768_1, object->f_0)) + (GT_LOAD_P(GenObj_front_08_GenObjNest_0008f768_1, object->f_0)->f_0 * 0x26d0))) + 0xfd8;
}
