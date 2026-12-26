/* GT PSP EBOOT 0x0008fdd0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 *gen_front_08_0008fdd0(GenObj_front_08_arg0_aedeb2 *object, u32 *object2)
{
  *object2 = GT_LOAD_P(GenObj_front_08_GenObjNest_0008fdd0_1, object->f_0)->f_4;
  gen_callee_f5a33f_fix29a18e_00375a88(((void *) object2) + 4, GT_LOAD_P(GenObj_front_08_GenObjNest_0008fdd0_1, object->f_0)->f_8, (*((s32 *) (((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_0008fdd0_1, object->f_0)) + 4))) << 5);
  return ((void *) (((void *) object2) + 4)) + ((*((s32 *) (((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_0008fdd0_1, object->f_0)) + 4))) * 0x20);
}
