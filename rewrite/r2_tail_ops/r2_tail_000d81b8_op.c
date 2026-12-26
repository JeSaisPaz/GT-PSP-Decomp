/* GT PSP EBOOT 0x000d81b8 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_tail_000d81b8_op(GenObj_t08_arg0_32845c *arg, s32 arg_b)
{
  s32 slot;
  slot = arg->f_30;
  if (arg->f_30 != arg_b)
  {
    arg->f_30 = arg_b;
    slot = arg_b;
  }
  GT_LOAD_P(GenObj_t08_GenObjNest_000d81b8_1, arg->f_130)->f_1 = ((s8)( slot));
  if (arg->f_640 == 0)
  {
    return;
  }
  r2_fn_000e249c(GT_LOAD_P(void, arg->f_640_ptr), ((u8)(arg->f_30)));
  return;
}
