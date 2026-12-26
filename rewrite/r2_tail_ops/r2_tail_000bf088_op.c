/* GT PSP EBOOT 0x000bf088 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000bf088_op(u32 arg, GenObj_t10_arg1_ce2c0b *arg_b)
{
  GenObj_t10_000bf088_tmp *item;
  (void) arg;
  if (GT_LOAD_P(GenObj_t10_GenObjNest_000bf088_1, arg_b->f_8)->f_3 == '\x04')
  {
    return;
  }
  r2_fn_000bee18(arg_b);
  item = ((void *)( GT_LOAD_P(void, arg_b->f_24_ptr)));
  if (0 < item->f_8)
  {
    r2_fn_000bee20(arg_b);
    item = ((void *)( GT_LOAD_P(void, arg_b->f_24_ptr)));
  }
  if (item->f_94 == '\0')
  {
    r2_fn_000be2c8(arg_b);
  }
  else
  {
    r2_fn_000bc66c(arg_b);
  }
  r2_fn_000b8a94(arg_b);
  return;
}
