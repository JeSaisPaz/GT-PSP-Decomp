/* GT PSP EBOOT 0x003cea80 - leaf helper */
#include "gen_bulk2_38_f.h"

void gen_38_f_003cea80(GenObj_38_f_arg0_dcc0bc *object, GenObj_38_f_arg1_0bfbea *object2)
{
  object->f_0 = GenBitsF32(GT_LOAD_P(GenObj_38_f_GenObjNest_003cea80_1, object2->f_0)->f_0);
  object->f_4 = GenBitsF32(GT_LOAD_P(GenObj_38_f_GenObjNest_003cea80_1, object2->f_0)->f_4);
  object->f_8 = GenBitsF32(GT_LOAD_P(GenObj_38_f_GenObjNest_003cea80_1, object2->f_0)->f_8);
  object->f_c = GenBitsF32(GT_LOAD_P(GenObj_38_f_GenObjNest_003cea80_1, object2->f_0)->f_c);
  return;
}
