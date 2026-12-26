/* GT PSP EBOOT 0x000cb328 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cb328_op(GenObj_t14_arg0_c5bb50 *arg)
{
  void *ref;
  s32 status;
  float fvalue;
  if ((arg->f_12c == 2) && ((ref = (((void *)( GT_LOAD_P(void, arg->f_128_ptr1)))) + 1, GT_STORE_P(arg->f_128_ptr2 , ((void *)( ref))), (((void *)( GT_LOAD_P(void, arg->f_124_ptr)))) <= ref)))
  {
    if (arg->f_94 == '\0')
    {
      arg->f_12c_u32 = 4;
      return;
    }
    arg->f_128 = 0;
  }
  if (arg->f_95 == '\0')
  {
    ref = r2_fn_b_000fa2fc(GT_LOAD_P(void, arg->f_c_ptr));
    if (ref != 0)
    {
      status = arg->f_12c;
      if (status == 0)
      {
              }
      else
      {
        if (status != 2)
        {
          if (status == 1)
          {
            fvalue = r2_fn_000f9b9c(ref, arg->f_128);
            arg->f_138 = fvalue;
            arg->f_e4 = 0;
            return;
          }
          return;
        }
              }
      fvalue = r2_fn_000f9c78(ref, (s32) (arg->f_128));
      arg->f_138 = fvalue;
      fvalue = r2_fn_000f9cf4(ref, arg->f_128);
      arg->f_13c = fvalue;
    }
  }
  else
  {
    arg->f_13c = GenBitsF32(((u32)( 0x42c80000)));
    arg->f_138 = GenBitsF32(((u32)( 0)));
  }
  return;
}
