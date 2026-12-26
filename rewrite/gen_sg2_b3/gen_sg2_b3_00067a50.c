/* GT PSP EBOOT 0x00067a50 - leaf helper */
#include "gen_sg2_b3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b3_00067a50(GenObj_sg2_b3_arg0_ff3fcf *value, GenObj_sg2_b3_arg1_d395c0 *object2)
{
  GenObj_sg2_b3_00067a50_tmp *entry;
  GenObj_sg2_b3_00067a50_ptr *entry2;
  GT_LOAD_P(GenObj_sg2_b3_00067a50_ptr, value->f_4)->f_68_u8 = 1;
  entry = (void *) GT_LOAD_FN(GenVfn_00067a50_1, GT_LOAD_P(GenVt_00067a50_object2, object2->f_0)->f_24)(object2, object2);
  if ((GT_LOAD_P(GenObj_sg2_b3_00067a50_ptr, value->f_4)->f_2c == 0) || (entry == 0))
  {
    return;
  }
  entry2 = gen_callee_eb015b_00078900((GenObj_sg2_b3_GenObjNest_00067a50_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b3_00067a50_ptr, value->f_4)) + 60));
  gen_callee_a8ef4e_002ed2ec(gt_fpu_from_bits(entry2->f_0), gt_fpu_from_bits(entry2->f_4), gt_fpu_from_bits(entry2->f_8), entry->f_4);
  gen_callee_e2bec1_002ed2d0(gt_ptr_from_u32(entry->f_4), 1, 1, 1);
  return;
}
