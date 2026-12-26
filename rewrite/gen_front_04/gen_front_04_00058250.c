/* GT PSP EBOOT 0x00058250 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00058250(GenObj_front_04_arg0_8e4a25 *object, s32 value2, u32 value3, u32 value4)
{
  return gen_callee_da5f2e_00059950(GT_LOAD_P(GenObj_front_04_GenObjNest_00058250_1, object->f_0)->f_0 + (value2 * 0x188), value3, value4);
}
