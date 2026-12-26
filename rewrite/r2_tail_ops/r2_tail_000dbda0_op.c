/* GT PSP EBOOT 0x000dbda0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000dbda0_op(GenObj_t15_arg0_390f3b *arg, u32 arg_b_word)
{
  u8 arg_b = (u8) arg_b_word;
  GenFrame_000dbda0 frame;
  void *ref;
  s32 index;
  GenObj_t15_000dbda0_tmp3 *item;
  void *ref_b;
  GenObj_t15_000dbda0_tmp5 *item_b;
  u32 outcome;
  u32 outcome_b;
  u32 cnt;
  s32 off;
  if (arg_b != '\0')
  {
    outcome = arg->f_138;
    ref_b = ((void *)( GT_LOAD_P(void, arg->f_640_ptr)));
    ref = r2_fn_d_000d5f80(arg);
    r2_fn_000e1148(ref_b, outcome, ref);
    r2_fn_000e0b80(GT_LOAD_P(void, arg->f_640_ptr), arg->f_138);
  }
  if (arg->f_27 != '\0')
  {
    item_b = ((void *)( GT_LOAD_P(void, arg->f_618_ptr)));
    index = r2_fn_000d8858(arg, item_b->f_22c);
    if (index == 0)
    {
      r2_fn_000ce674(item_b, frame.f_50);
      r2_fn_000e0c28(GT_LOAD_P(void, arg->f_640_ptr), item_b->f_22c, item_b->f_230, 0, item_b->f_234, frame.f_50);
    }
  }
  off = 0;
  for (index = 0; cnt = r2_fn_b_000d5f80(arg), ((s32) (((u32) index))) < ((s32) cnt); index = index + 1)
  {
    item = (GenObj_t15_000dbda0_tmp3 *) (void *) (((u8 *) GT_LOAD_P(void, arg->f_c0_ptr)) + off);
    if ((item->f_c == 0) || (item->f_10 == '\0'))
    {
      r2_fn_000e28f8(GT_LOAD_P(void, arg->f_640_ptr), index);
    }
    else
    {
      r2_fn_000e2864(GT_LOAD_P(void, arg->f_640_ptr), index);
    }
    off = off + 0x2f8;
  }

  index = r2_fn_000fa2a4(gt_ptr_from_u32(arg->f_14));
  if (index == 0)
  {
    r2_fn_000e2b84(GT_LOAD_P(void, arg->f_640_ptr));
    ref = ((void *)( GT_LOAD_P(void, arg->f_640_ptr)));
  }
  else
  {
    r2_fn_000e2b0c(GT_LOAD_P(void, arg->f_640_ptr));
    ref = ((void *)( GT_LOAD_P(void, arg->f_640_ptr)));
  }
  outcome_b = r2_fn_b_000d5f80(arg);
  r2_fn_000e2a14(ref, outcome_b);
  ref_b = ((void *)( GT_LOAD_P(void, arg->f_640_ptr)));
  ref = r2_fn_a_000d6160(arg);
  r2_fn_000e298c(ref_b, ref);
  return;
}
