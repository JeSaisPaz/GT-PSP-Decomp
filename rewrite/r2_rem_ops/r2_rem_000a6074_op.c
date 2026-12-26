/* GT PSP EBOOT 0x000a6074 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

void r2_rem_000a6074_op(GenObj_rem_arg0_a54478 *value, GenObj_rem_arg1_dcc0bc *object2)
{
  GenFrame_000a6074 frame;
  GenObj_rem_000a6074_tmp *entry;
  float fvalue;
  float fvalue2;
  float fvalue3;
  entry = GT_LOAD_P(GenObj_rem_000a6074_tmp, value->f_8);
  if (entry != 0)
  {
    fvalue = (float) gen_callee_00151cc8(entry->f_34, entry->f_c, value->f_4);
    fvalue2 = gen_callee_00151dd0(GT_LOAD_P(GenObj_rem_000a6074_tmp, value->f_8)->f_34, GT_LOAD_P(GenObj_rem_000a6074_tmp, value->f_8)->f_c, value->f_4);
    fvalue3 = gen_callee_00151d4c(GT_LOAD_P(GenObj_rem_000a6074_tmp, value->f_8)->f_34, GT_LOAD_P(GenObj_rem_000a6074_tmp, value->f_8)->f_c, value->f_4);
    gen_callee_00348804(-fvalue, fvalue2, fvalue3, &frame.f_30);
    gen_callee_00347864(&frame.f_30, ((void *) GT_LOAD_P(GenObj_rem_000a6074_tmp, value->f_8)) + 400);
    fvalue = (float) gen_callee_00346744(&frame.f_30);
    gen_callee_003466a0(1.0f / GenSqrtF(fvalue), &frame.f_30);
    object2->f_4 = gt_fpu_from_bits(frame.f_2c);
    object2->f_0 = gt_fpu_from_bits(frame.f_30);
    object2->f_c = gt_fpu_from_bits(frame.f_24);
    object2->f_8 = gt_fpu_from_bits(frame.f_28);
  }
  return;
}
