/* GT PSP EBOOT 0x000ebc74 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ebc74_op(GenObj_t09_arg0_879a6f *arg, s32 arg_b)
{
  GenFrame_000ebc74 frame;
  u16 *ref;
  if (((-1) < arg_b) && (arg_b < arg->f_e0))
  {
    frame.f_20[0] = arg_b;
    ref = r2_fn_003b4a64(arg->f_dc, GT_LOAD_P(void, arg->f_e4_ptr2), frame.f_20);
    GT_STORE_P(arg->f_e4_ptr3 , ((void *)( ref)));
    if (ref != ((((void *)( GT_LOAD_P(void, arg->f_dc_ptr)))) + (arg->f_e0 * 2)))
    {
      *ref = 0xffff;
    }
    *(((u8 *)( ((((void *)( GT_LOAD_P(void, arg->f_d4_ptr)))) + frame.f_20[0])))) = 0;
    r2_fn_000ebc00(arg, frame.f_20[0]);
  }
  return;
}
