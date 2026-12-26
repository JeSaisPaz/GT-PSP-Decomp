/* GT PSP EBOOT 0x000ca848 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC optimize ("O1")

u32 r2_tail_000ca848_op(GenObj_t03_arg0_fc5cb8 *arg)
{
  return r2_fn_000d0c9c((((void *)( GT_LOAD_P(void, arg->f_4_ptr)))) + 4);
}
