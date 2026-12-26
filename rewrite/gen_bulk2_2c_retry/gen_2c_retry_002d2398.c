/* GT PSP EBOOT 0x002d2398 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d2398(s32 value, GenObj_2c_retry_arg1_34458b *object2)
{
  GT_LOAD_FN(GenVfn_002d2398_1, GT_LOAD_P(GenVt_002d2398_object2, object2->f_0)->f_1c)(object2, object2);
  GT_LOAD_FN(GenVfn_002d2398_1, GT_LOAD_P(GenVt_002d2398_object2, object2->f_0)->f_2c)(object2, 0);
  GT_LOAD_FN(GenVfn_002d2398_1, GT_LOAD_P(GenVt_002d2398_object2, object2->f_0)->f_0)(object2, 0);
  gen_callee_ee9b80_002d2334(value + 8, object2);
  return;
}
