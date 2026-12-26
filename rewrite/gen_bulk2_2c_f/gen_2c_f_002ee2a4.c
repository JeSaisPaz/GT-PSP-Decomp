/* GT PSP EBOOT 0x002ee2a4 - leaf helper */
#include "gen_bulk2_2c_f.h"
#include "../include/gt_fpu.h"

void gen_2c_f_002ee2a4(GenObj_2c_f_arg0_ee664e *value, void *value2)
{
  GenFrame_002ee2a4 frame;
  GenObj_2c_f_002ee2a4_tmp *entry;
  u32 result;
  u32 result2;
  if ((value->f_18 == 0.0f) && (value->f_1c == 1.0f))
  {
    gen_callee_002ee4b0(gt_u32_from_ptr(value), value2);
  }
  else
  {
    entry = gen_callee_002ee840(value2);
    if (entry == 0)
    {
      gen_callee_003511a8(&frame.f_30, frame.f_2c);
      gen_callee_00354960(gt_fpu_from_bits(value->f_18_u32), gt_fpu_from_bits(value->f_1c_u32));
      gen_callee2_002ee4b0(value, value2);
      gen_callee_00354960(gt_fpu_from_bits(frame.f_30), gt_fpu_from_bits(frame.f_2c[0]));
    }
    else
    {
      result2 = entry->f_20;
      result = entry->f_24;
      gen_callee2_002f6404(gt_fpu_from_bits(value->f_18_u32), gt_fpu_from_bits(value->f_1c_u32), entry);
      gen_callee_00354960(gt_fpu_from_bits(value->f_18_u32), gt_fpu_from_bits(value->f_1c_u32));
      gen_callee2_002ee4b0(value, value2);
      gen_callee2_002f6404(gt_fpu_from_bits(result2), gt_fpu_from_bits(result), entry);
    }
  }
  return;
}
