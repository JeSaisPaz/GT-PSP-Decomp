/* GT PSP EBOOT 0x000ef140 - adapted operation */
#include "r2_tail_ops.h"
extern u8 gen_data_004862a0[];

void r2_tail_000ef140_op(GenObj_t14_arg0_fc5cb8 *arg, GenObj_t14_arg1_dcc0bc *ctx_b)
{
  GenFrame_000ef140 frame;
  u8 slot;
  u32 outcome;
  GenObj_t14_000ef140_tmp2 *item;
  float fvalue;
  float fvalue2;
  item = (((void *)( GT_LOAD_P(void, arg->f_4_ptr)))) + ((s32) gt_fpu_bits(ctx_b->f_c) * 0x40);
  outcome = r2_fn_000ef084(arg, ctx_b);
  slot = item->f_2;
  r2_fn_003540f0(gt_fpu_from_bits(item->f_14), &frame.f_60, &frame.f_5c);
  fvalue2 = ctx_b->f_0;
  frame.f_3c = ctx_b->f_4;
  frame.f_50 = ctx_b->f_8;
  frame.f_40 = GenMulF(item->f_8, GenAddF(frame.f_5c, frame.f_60));
  fvalue = GenMulF(GenSubF(frame.f_5c, frame.f_60), item->f_8);
  frame.f_30 = GenSubF(frame.f_3c, frame.f_40);
  frame.f_54 = GenAddF(frame.f_40, frame.f_3c);
  frame.f_4c = GenSubF(fvalue2, frame.f_40);
  frame.f_48 = GenAddF(fvalue, frame.f_3c);
  frame.f_34 = GenSubF(fvalue2, fvalue);
  frame.f_58 = GenAddF(fvalue, fvalue2);
  frame.f_40 = GenAddF(frame.f_40, fvalue2);
  frame.f_3c = GenSubF(frame.f_3c, fvalue);
  frame.f_44 = frame.f_50;
  frame.f_38 = frame.f_50;
  frame.f_2c = frame.f_50;
  r2_fn_000eef90(arg, &frame.f_58, ((((u32)( (slot >> 6)))) * 0x20) + gt_u32_from_ptr(gen_data_004862a0), outcome, outcome, 4);
  return;
}
