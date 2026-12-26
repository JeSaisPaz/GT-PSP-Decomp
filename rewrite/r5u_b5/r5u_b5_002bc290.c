/* GT PSP EBOOT 0x002bc290 - inner object check and callback. */
#include "r5u_b5.h"

s32 r5u_b5_002bc290(u32 unused, R5uB5Arg_002bc290 *arg)
{
 R5uB5Vt_002bc290 *inner;
 s32 result;
 (void) unused;
 inner = GT_LOAD_P(R5uB5Vt_002bc290, arg->f_8);
 result = r5u_callee_00308880(arg);
 if (result >= 0)
 {
  s32 (*callback)(u32 value);
  callback = GT_LOAD_FN(GtFn_R5uB5Vt_002bc290_f_130, inner->f_130);
  result = -1;
  if (callback != 0)
  {
   result = callback(inner->f_134);
  }
  r5u_callee_0030871c(arg);
 }
 return result;
}
