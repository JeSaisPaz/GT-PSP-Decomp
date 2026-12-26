/* GT PSP EBOOT 0x000784c4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000784c4(GenObj_front_06_arg0_5f5451 *value, GenObj_front_06_arg1_5669d3 *object2, void *value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  s32 state;
  state = GT_LOAD_FN(GenVfn_000784c4_1, GT_LOAD_P(GenVt_000784c4_object2, object2->f_0)->f_28)(object2, value3, value3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7);
  if (state == 0)
  {
    gen_callee_a7fca4_000782f8(value->f_4, object2, value3);
    return;
  }
  return;
}
