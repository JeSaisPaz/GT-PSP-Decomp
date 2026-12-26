/* GT PSP EBOOT 0x0009c394 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009c394(GenObj_front_08_arg0_d25ae6 *value)
{
  return (u16) (GT_LOAD_P(GenObj_front_08_GenObjNest_0009c394_1, value->f_c)->f_abe & 0x3f);
}
