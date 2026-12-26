/* GT PSP EBOOT 0x000d3658 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d3658_op(GenObj_t05_arg0_f7a1b5 *arg, u32 arg_b, u32 arg_c, u32 arg_d, u32 arg_e)
{
  GenObj_t05_000d3658_tmp *item;
  (void) arg_b;
  if ((arg->f_640 == 0) || ((item = r2_fn_a_000d5b9c(arg, arg_b), item->f_1c != 1)))
  {
    return;
  }
  r2_fn_a_000e06dc(GT_LOAD_P(void, arg->f_640_ptr), item->f_2e4, arg_c, arg_d, arg_e);
  return;
}
