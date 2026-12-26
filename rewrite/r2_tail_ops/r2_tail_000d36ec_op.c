/* GT PSP EBOOT 0x000d36ec - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d36ec_op(GenObj_t04_arg0_f7a1b5 *arg, u32 value2)
{
  GenObj_t04_000d36ec_tmp *item;
  if ((arg->f_640 == 0) || ((item = r2_fn_b_000d5b9c(arg, value2), item->f_1c != 1)))
  {
    return;
  }
  r2_fn_a_000e0704(GT_LOAD_P(void, arg->f_640_ptr), item->f_2e4);
  return;
}
