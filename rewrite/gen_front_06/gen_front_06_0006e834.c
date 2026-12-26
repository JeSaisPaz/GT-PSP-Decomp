/* GT PSP EBOOT 0x0006e834 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006e834(GenObj_front_06_arg0_160fd2 *value, GenObj_front_06_arg1_139da2 *object2)
{
  GenFrame_0006e834 frame;
  GT_LOAD_FN(GenVfn_0006e834_1, GT_LOAD_P(GenVt_0006e834_object2, object2->f_0)->f_c)(frame.f_50, object2);
  gen_callee_2d8359_0034a734(((void *) value) + 0x80, frame.f_50);
  GT_LOAD_FN(GenVfn_0006e834_2, GT_LOAD_P(GenVt_0006e834_object2, object2->f_0)->f_8)(frame.f_90, object2);
  gen_callee_2d8359_0034a734(((void *) value) + 0xc0, frame.f_90);
  value->f_74 = 1;
  return;
}
