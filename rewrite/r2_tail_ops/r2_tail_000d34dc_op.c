/* GT PSP EBOOT 0x000d34dc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d34dc_op(GenObj_t05_arg0_f7a1b5 *arg, u32 arg_b, u32 arg_c, u32 arg_d_word)
{
  u8 arg_d = (u8) arg_d_word;
  GenObj_t05_000d34dc_tmp *item;
  if ((arg->f_640 == 0) || ((item = r2_fn_a_000d5b9c(arg, arg_c), item->f_1c != 1)))
  {
    return;
  }
  r2_fn_a_000e06f0(GT_LOAD_P(void, arg->f_640_ptr), arg_b, item->f_2e4, arg_d);
  return;
}
