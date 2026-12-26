/* GT PSP EBOOT 0x00099b3c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00099b3c(GenObj_front_08_arg0_ffb2be *object, GenObj_front_08_arg1_e0f7a6 *value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  s32 state;
  state = GT_LOAD_FN(GenVfn_00099b3c_1, GT_LOAD_P(GenVt_00099b3c_object, object->f_0)->f_20)(object, value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  if (state == 0)
  {
    return;
  }
  gen_callee_b9206a_00096b24(value2->f_1c, ((void *) object) + 0x28, value3, value2->f_25);
  return;
}
