/* GT PSP EBOOT 0x00114b48 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r2_sample_00114b48(GenObj_r2_sample_arg0_9900e3 *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  GT_LOAD_FN(GenVfn_00114b48_1, GT_LOAD_P(GenVt_00114b48_object, object->f_0)->f_44)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6);
  object->f_3fc = 1;
  object->f_404 = 0;
  object->f_40c = 0;
  return;
}
