/* GT PSP EBOOT 0x00094744 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00094744(u32 value, GenObj_front_08_arg1_943218 *object2, u32 value3)
{
  GenFrame_00094744 frame;
  u32 result;
  u32 result2;
  result = gen_callee_a80b01_00149934(value, value3);
  result2 = GT_LOAD_FN(GenVfn_00094744_1, GT_LOAD_P(GenVt_00094744_object2, object2->f_0)->f_c)(object2, result, frame.f_20);
  gen_callee_2be4a9_001499a0(value, value3, frame.f_20);
  return result2;
}
