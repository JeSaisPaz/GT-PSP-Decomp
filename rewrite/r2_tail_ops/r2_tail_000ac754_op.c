/* GT PSP EBOOT 0x000ac754 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000ac754_op(GenObj_t05_arg0_63a82c *arg)
{
  r2_fn_00330888((((void *)( arg))) + 0x20);
  r2_fn_0038f55c((((void *)( arg))) + 8, arg->f_10);
  GT_STORE_P(arg->f_18_ptr2 , (((void *)( arg))) + 0xc);
  arg->f_1c = 0;
  GT_STORE_P(arg->f_14_ptr2 , (((void *)( arg))) + 0xc);
  arg->f_10 = 0;
  return r2_fn_00330b24((((void *)( arg))) + 0x20);
}
