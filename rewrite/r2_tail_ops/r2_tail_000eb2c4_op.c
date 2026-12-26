/* GT PSP EBOOT 0x000eb2c4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000eb2c4_op(GenObj_t11_arg0_4518ee *arg, GenObj_t11_arg1_b293d0 *ctx_b)
{
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  GenObj_t11_arg1_b293d0 *item;
  u32 *ref;
  r2_fn_a_003304e0((((void *)( arg))) + 4);
  ref = (((void *)( ctx_b))) + 0x120;
  item = ((void *)( (&arg->f_160)));
  do
  {
    slot = ctx_b->f_4;
    slot_b = ctx_b->f_8;
    slot_c = ctx_b->f_c;
    item->f_0 = ctx_b->f_0;
    ctx_b = (((void *)( ctx_b))) + 0x10;
    item->f_4 = slot;
    item->f_8 = slot_b;
    item->f_c = slot_c;
    item = (((void *)( item))) + 0x10;
  }
  while ((((void *)( ctx_b))) != ref);
  arg->f_280 = 1;
  r2_fn_b_0033057c((((void *)( arg))) + 4);
  return;
}
