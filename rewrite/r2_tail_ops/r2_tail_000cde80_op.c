/* GT PSP EBOOT 0x000cde80 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cde80_op(GenObj_t10_arg0_a0a847 *arg)
{
  void *ref;
  void *ref_b;
  GenObj_t10_000cde80_tmp3 *item;
  s32 index;
  index = 0;
  ref_b = (((void *)( arg))) + 0x14c;
  item = ((void *)( arg));
  ref = arg;
  do
  {
    ref = (((void *)( ref))) + 0xc;
    r2_fn_000cdd90(ref);
    index = index + 1;
    item->f_cc = 0;
    r2_fn_000cdd90(ref_b);
    ref_b = (((void *)( ref_b))) + 0xc;
    item = (((void *)( item))) + 4;
  }
  while (index != 0x10);
  r2_fn_b_000cdd90((((void *)( arg))) + 0x20c);
  arg->f_218 = 0;
  r2_fn_b_000cdd90((((void *)( arg))) + 0x220);
  return;
}
