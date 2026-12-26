/* GT PSP EBOOT 0x0008fe30 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 *gen_front_08_0008fe30(GenObj_front_08_arg0_3778fc *object, u32 *object2)
{
  GT_LOAD_P(GenObj_front_08_GenObjNest_0008fe30_1, object->f_0)->f_4 = *object2;
  gen_callee_95a13e_fix23f547_00375a88(GT_LOAD_P(GenObj_front_08_GenObjNest_0008fe30_1, object->f_0)->f_8, ((void *) object2) + 4, (*((s32 *) (((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_0008fe30_1, object->f_0)) + 4))) << 5);
  return ((void *) (((void *) object2) + 4)) + ((*((s32 *) (((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_0008fe30_1, object->f_0)) + 4))) * 0x20);
}
