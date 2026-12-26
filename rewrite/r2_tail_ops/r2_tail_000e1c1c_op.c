/* GT PSP EBOOT 0x000e1c1c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e1c1c_op(GenObj_t09_arg0_ba98b7 *ctx, u32 arg_b, s32 arg_c)
{
  u32 outcome;
  GenObj_t09_000e1c1c_tmp2 *item;
  (void) arg_b;
  item = GT_LOAD_P(GenObj_t09_000e1c1c_tmp2, ctx->f_0);
  if (item->f_4d0 != arg_c)
  {
    if (item->f_4cc != 0)
    {
      r2_fn_00331254(item->f_4cc);
      item->f_4cc_u32 = 0;
      item->f_4d0_u32 = 0;
    }
    if (arg_c != 0)
    {
      outcome = r2_fn_003275e0(arg_c);
      item->f_4cc_u32 = outcome;
      item->f_4d0 = arg_c;
    }
  }
  return;
}
