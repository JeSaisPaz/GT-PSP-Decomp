/* GT PSP EBOOT 0x000c7958 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c7958_op(GenObj_t06_arg0_1db263 *arg, u32 arg_b, u32 arg_c)
{
  void *ref;
  s32 index;
  index = 0;
  arg->f_8 = arg_c;
  do
  {
    ref = r2_fn_000c7360(index);
    index = index + 1;
    r2_fn_000c734c(ref, arg_b);
  }
  while (index != 4);
  return;
}
