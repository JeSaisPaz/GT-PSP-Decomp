/* GT PSP EBOOT 0x000d2a50 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d2a50_op(GenObj_t10_arg0_7af76a *arg, s32 arg_b, GenObj_t10_arg2_5a3ef1 *ctx_c)
{
  u16 slot;
  u16 slot_b;
  u16 slot_c;
  GenObj_t10_000d2a50_ptr *item;
  slot = ctx_c->f_6;
  slot_b = ctx_c->f_2;
  slot_c = ctx_c->f_4;
  item = (((void *)( GT_LOAD_P(void, arg->f_598_ptr)))) + (arg_b * 8);
  item->f_0 = ctx_c->f_0;
  item->f_2 = slot_b;
  item->f_4 = slot_c;
  item->f_6 = slot;
  item->f_0_u8 = 0;
  if (arg->f_640 == 0)
  {
    return;
  }
  r2_fn_a_000e0b6c(GT_LOAD_P(void, arg->f_640_ptr), arg_b, item);
  return;
}
