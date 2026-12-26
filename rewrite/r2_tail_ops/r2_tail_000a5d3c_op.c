/* GT PSP EBOOT 0x000a5d3c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a5d3c_op(GenObj_t02_arg0_67a1c3 *arg, GenObj_t02_arg1_c76783 *ctx_b)
{
  GenFrame_000a5d3c frame;
  GenObj_t02_000a5d3c_tmp *item;
  float fvalue;
  u32 outcome;
  item = GT_LOAD_P(GenObj_t02_000a5d3c_tmp, arg->f_8);
  if (item != 0)
  {
    fvalue = r2_fn_00151e54(gt_fpu_from_bits(item->f_34), item->f_c, arg->f_4);
    outcome = gt_fpu_bits(r2_fn_00152650(gt_fpu_from_bits(GT_LOAD_P(GenObj_t02_000a5d3c_tmp, arg->f_8)->f_34), GT_LOAD_P(GenObj_t02_000a5d3c_tmp, arg->f_8)->f_c, arg->f_4));
    frame.f_28 = gt_fpu_bits(r2_fn_001526f0(gt_fpu_from_bits(GT_LOAD_P(GenObj_t02_000a5d3c_tmp, arg->f_8)->f_34), GT_LOAD_P(GenObj_t02_000a5d3c_tmp, arg->f_8)->f_c, arg->f_4));
    frame.f_30 = fvalue;
    frame.f_2c = outcome;
    r2_fn_a_00346ce0(&frame.f_30, (((void *)( GT_LOAD_P(GenObj_t02_000a5d3c_tmp, arg->f_8)))) + 0x150, &frame.f_30);
    ctx_b->f_4 = GenBitsF32(((u32)( frame.f_2c)));
    ctx_b->f_0 = frame.f_30;
    ctx_b->f_8 = GenBitsF32(((u32)( frame.f_28)));
  }
  return;
}
