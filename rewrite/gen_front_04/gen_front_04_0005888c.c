/* GT PSP EBOOT 0x0005888c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005888c(GenObj_front_04_arg0_4a5a29 *object)
{
  s32 offset;
  offset = GT_LOAD_P(GenObj_front_04_GenObjNest_0005888c_1, object->f_0)->f_30;
  if (0 < offset)
  {
    GT_LOAD_P(GenObj_front_04_GenObjNest_0005888c_1, object->f_0)->f_30 = offset + (-1);
  }
  return;
}
