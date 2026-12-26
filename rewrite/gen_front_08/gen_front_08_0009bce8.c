/* GT PSP EBOOT 0x0009bce8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009bce8(GenObj_front_08_arg0_7f3e50 *value, GenObj_front_08_arg1_c76783 *object2, GenObj_front_08_arg2_06c8fa *object3)
{
  u32 word;
  object2->f_0 = GenNegF(GT_LOAD_P(GenObj_front_08_GenObjNest_0009bce8_1, value->f_8)->f_98);
  object2->f_4 = GenNegF(GT_LOAD_P(GenObj_front_08_GenObjNest_0009bce8_1, value->f_8)->f_9c);
  object2->f_8 = GenNegF(GT_LOAD_P(GenObj_front_08_GenObjNest_0009bce8_1, value->f_8)->f_90);
  word = *((u32 *) (((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_0009bce8_1, value->f_8)) + 0x98));
  object3->f_4 = 0;
  object3->f_0 = GenBitsF32((u32) word);
  object3->f_8 = GT_LOAD_P(GenObj_front_08_GenObjNest_0009bce8_1, value->f_8)->f_94;
  return;
}
