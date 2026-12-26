/* GT PSP EBOOT 0x00149484 - leaf helper */
#include "r3_gen_rows.h"

u32 gen_r3_rows_00149484(GenObj_r3_rows_arg0_bd4cc2 *value, s32 value2, GenObj_r3_rows_arg2_5f8e73 *object3, GenObj_r3_rows_arg3_5f5451 *value4, s32 value5)
{
  GenObj_r3_rows_00149484_tmp *entry;
  u32 result;
  if ((value2 < value->f_8) && ((entry = gen_callee_00148f40(value, value2), entry->f_4 != 0)))
  {
    entry->f_8 = 0;
    result = gen_callee2_00148ff8(value, value2);
    gen_callee_0013d510(gt_ptr_from_u32(result), 0, 0xffffffff, 0xffffffff, 0, object3->f_0, gt_fpu_neg(object3->f_8), object3->f_4, value4->f_4);
    gen_callee_001519b8(0.0f, result);
    if (0 < value5)
    {
      gen_callee_0013c610(gt_fpu_mul(gt_fpu_cvt_s_w(value5), 0.2777778f), result);
    }
    gen_callee_00141ee8(result);
    gen_callee_00152540(result);
    gen_callee_001527c0(result);
    gen_callee_00152b20(result);
    gen_callee_0015500c(value, value2);
    result = 1;
  }
  else
  {
    result = 0;
  }
  return result;
}


