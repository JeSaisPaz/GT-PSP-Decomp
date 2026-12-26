/* GT PSP EBOOT 0x000ce9b0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ce9b0_op(GenObj_t12_arg0_1db263 *arg)
{
  void *ref;
  s32 index;
  index = 0x10;
  arg->f_8 = 0;
  ref = arg;
  do
  {
    ref = (((void *)( ref))) + 0xc;
    index = index - 1;
    r2_fn_000cdd90(ref);
  }
  while (index != 0);
  ref = (((void *)( arg))) + 0x14c;
  index = 0x10;
  do
  {
    index = index - 1;
    r2_fn_000cdd90(ref);
    ref = (((void *)( ref))) + 0xc;
  }
  while (index != 0);
  r2_fn_b_000cdd90((((void *)( arg))) + 0x20c);
  r2_fn_b_000cdd90((((void *)( arg))) + 0x220);
  r2_fn_b_000cdd90((((void *)( arg))) + 0x22c);
  ref = (((void *)( arg))) + 0x238;
  index = 0x10;
  do
  {
    index = index - 1;
    r2_fn_000cdd90(ref);
    ref = (((void *)( ref))) + 0xc;
  }
  while (index != 0);
  r2_fn_b_000cdd90((((void *)( arg))) + 0x2f8);
  r2_fn_000cdf30(arg);
  return;
}
