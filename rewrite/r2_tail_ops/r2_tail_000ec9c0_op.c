/* GT PSP EBOOT 0x000ec9c0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ec9c0_op(GenObj_t08_arg0_9862ea *arg, s32 arg_b)
{
  GenFrame_000ec9c0 frame;
  u16 *ref;
  if (((-1) < arg_b) && (arg_b < arg->f_e0))
  {
    frame.f_20[0] = arg_b;
    ref = r2_fn_003b490c(GT_LOAD_P(void, arg->f_dc_ptr), GT_LOAD_P(void, arg->f_e4_ptr1), frame.f_20);
    if ((((void *)( ref))) == GT_LOAD_P(void, arg->f_e4_ptr1))
    {
      *ref = ((s16)( frame.f_20[0]));
      GT_STORE_P(arg->f_e4_ptr2 , ((void *)( ((((void *)( ref))) + 2))));
    }
  }
  return;
}
