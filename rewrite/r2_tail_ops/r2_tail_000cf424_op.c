/* GT PSP EBOOT 0x000cf424 - adapted operation */
#include "r2_tail_ops.h"

GenObj_t12_arg0_963ca6 *r2_tail_000cf424_op(GenObj_t12_arg0_963ca6 *arg, GenObj_t12_arg1_83264c *ctx_b, s32 arg_c, u32 arg_d)
{
  GenFrame_000cf424 frame;
  u8 outcome;
  s32 status;
  s32 status_b;
  void *ref;
  u32 outcome_b;
  r2_fn_000cef9c(arg);
  ref = GT_LOAD_P(void, GT_LOAD_P(GenObj_t12_GenObjNest_000cf424_1, ctx_b->f_0)->f_14_ptr);
  outcome_b = GT_LOAD_P(GenObj_t12_GenObjNest_000cf424_1, ctx_b->f_0)->f_61c;
  if (arg_c == 0)
  {
    status = r2_fn_000fa388(ref, arg_d, arg, ((void *) arg) + 0xc);
    status_b = r2_fn_000d6160(GT_LOAD_P(GenObj_t12_GenObjNest_000cf424_1, ctx_b->f_0));
    if (status_b <= status)
    {
      outcome = r2_fn_000fa3c0(ref, arg_d, arg, (((void *)( arg))) + 0xc);
      arg->f_20 = outcome;
    }
  }
  else
  {
    outcome = r2_fn_000fa470(ref, arg_d, arg, (((void *)( arg))) + 0xc);
    arg->f_20 = outcome;
  }
  if (arg->f_20 != '\0')
  {
    frame.f_2c = 0xffffffff;
    frame.f_30 = 0;
    arg->f_4 = GenAddF(arg->f_4, 3.0f);
    r2_fn_000ced10(outcome_b, frame.f_60, arg);
  }
  return arg;
}
