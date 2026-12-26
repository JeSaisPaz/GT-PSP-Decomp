/* GT PSP EBOOT 0x000c0ffc - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000c0ffc_op(GenObj_t09_arg0_c77ae2 *arg, s32 arg_b, GenObj_t09_arg2_c76783 *ctx_c)
{
  s32 status;
  GenObj_t09_000c0ffc_ptr *item;
  status = r2_fn_000f6ed4(GT_LOAD_P(void, arg->f_10_ptr));
  if (((-1) < arg_b) && (arg_b < status))
  {
    item = r2_fn_000f6f3c(GT_LOAD_P(void, arg->f_10_ptr), arg_b);
    if (item == 0)
    {
      return 0;
    }
    if (ctx_c != 0)
    {
      ctx_c->f_0 = GenBitsF32(((u32)( item->f_0)));
      ctx_c->f_4 = GenBitsF32(((u32)( item->f_4)));
      ctx_c->f_8 = GenBitsF32(((u32)( item->f_8)));
      return 1;
    }
  }
  return 0;
}
