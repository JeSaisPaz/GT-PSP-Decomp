/* GT PSP EBOOT 0x00327760 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r6_sample_00327760(GenObj_r6_sample_arg0_ddb502 *object, s32 value2, s32 value3, s32 value4)
{
  u32 result;
  result = gen_callee_003276f4(object);
  object->f_4 = value2;
  object->f_8 = value3;
  object->f_c = value4;
  object->f_10 = 0;
  GT_LOAD_FN(GenVfn_00327760_1, GT_LOAD_P(GenVt_00327760_object, object->f_0)->f_8)(object);
  return result;
}
