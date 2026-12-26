/* GT PSP EBOOT 0x00058290 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_04_00058290(GenObj_front_04_arg0_1c1768 *object, s32 value2)
{
  return gen_callee_b85dda_000599e4(GT_LOAD_P(GenObj_front_04_GenObjNest_00058290_1, object->f_0)->f_0 + (value2 * 0x188));
}
