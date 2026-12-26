/* GT PSP EBOOT 0x000c0dbc - adapted operation */
#include "r2_tail_ops.h"

float r2_tail_000c0dbc_op(GenObj_t12_arg0_c77ae2 *arg, GenObj_t12_arg1_db50ed *ctx_b)
{
  GenFrame_000c0dbc frame;
  s32 status;
  void *ref;
  float fvalue;
  frame.f_5c = ctx_b->f_4;
  if ((frame.f_5c < 0) || (frame.f_5c == 0))
  {
    frame.f_58 = ctx_b->f_8;
    frame.f_54 = GenAddF((float) ctx_b->f_c, 1000.0f);
    frame.f_50 = ctx_b->f_10;
    frame.f_18 = -1;
    frame.f_1c = 0;
    status = r2_fn_a_000f6b84(GT_LOAD_P(void, arg->f_10_ptr), frame.f_4c, &frame.f_58);
    if (status == 0)
    {
      return 0.0f;
    }
    ref = ((void *)( GT_LOAD_P(void, arg->f_10_ptr)));
    frame.f_5c = frame.f_18;
    frame.f_60 = frame.f_1c;
  }
  else
  {
    ref = ((void *)( GT_LOAD_P(void, arg->f_10_ptr)));
    frame.f_60 = ctx_b->f_0;
  }
  fvalue = r2_fn_000f7a1c(ref, &ctx_b->f_8, &frame.f_60);
  return fvalue;
}
