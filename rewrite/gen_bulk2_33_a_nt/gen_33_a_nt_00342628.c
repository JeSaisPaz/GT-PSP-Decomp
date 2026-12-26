/* GT PSP EBOOT 0x00342628 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_00342628(GenObj_33_a_nt_arg0_d3038a *object, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
  GT_LOAD_FN(GenVfn_00342628_1, GT_LOAD_P(GenVt_00342628_object, object->f_0)->f_a4)(object, 0xffffffff, gt_ptr_from_u32(value3), fvalue4);
  gen_callee_0031bda4(((void *) object) + 0x2c);
  return;
}
