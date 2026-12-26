/* GT PSP EBOOT 0x002c3edc - queue worker loop. */
#include "r5u_b6.h"

void r5u_b6_002c3edc(R5uB6Arg_002c3edc *param)
{
 for (;;)
 {
  void *lock;
  u32 value2;
  u32 value1;
  void (*callback)(u32 value);
  r5u_callee_0032a0b0();
  r5u_callee_00324c44(GT_LOAD_P(void, param->f_4));
  if (param->f_c == 0)
  {
   break;
  }
  lock = GT_LOAD_P(void, param->f_8);
  r5u_callee_00330888(lock);
  value2 = param->f_18;
  value1 = param->f_14;
  callback = GT_LOAD_FN(GtFn_R5uB6Arg_002c3edc_f_10, param->f_10);
  r5u_callee_00330b24(lock);
  r5u_callee_0032a0ec(value2);
  if (callback != 0)
  {
   callback(value1);
  }
  lock = GT_LOAD_P(void, param->f_8);
  r5u_callee_00330888(lock);
  param->f_d = 0;
  r5u_callee_00324be8(lock);
  r5u_callee_00330b24(lock);
 }
}
