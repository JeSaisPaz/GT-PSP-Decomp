/* GT PSP EBOOT 0x00086490 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00086490(GenObj_front_08_arg0_8d2735 *object, GenObj_front_08_arg1_339e38 *value2, GenObj_front_08_arg2_049b57 *object3)
{
  s32 state;
  s32 result;
  gen_callee_b04536_00085d90(((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_00086490_1, object->f_0)) + 8, value2, object3);
  if (((object3 == 0) || ((state = GT_LOAD_FN(GenVfn_00086490_1, GT_LOAD_P(GenVt_00086490_object3, object3->f_0)->f_68)(object3), state == 0))) || (value2->f_10 == 0))
  {
    return;
  }
  gen_callee_74e724_00317eec(((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_00086490_1, object->f_0)) + 0x100, value2->f_10);
  result = GT_LOAD_P(GenObj_front_08_GenObjNest_00086490_1, object->f_0)->f_104;
  gen_callee_841a12_000862a8(((void *) (((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_00086490_1, object->f_0)) + (result * 0x50))) + 0x10, object3);
  gen_callee_b24f33_00318324(((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_00086490_1, object->f_0)) + 0x100, result);
  return;
}
