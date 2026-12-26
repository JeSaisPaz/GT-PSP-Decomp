/* GT PSP EBOOT 0x000ad6e0 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000ad6e0_op(GenObj_t11_arg0_41c460 *arg, u32 arg_b, GenObj_t11_arg2_183d94 *ctx_c)
{
  u8 slot;
  s32 outcome;
  GenObj_t11_000ad6e0_tmp2 *item;
  outcome = r2_fn_000ad6a4(arg_b);
  if ((ctx_c != 0) && ((item = GT_LOAD_P(void, *(((GT_PTR32(void) *)( ((((void *)( ((((void *)( arg))) + (outcome * 4))))) + 0x2cc))))), item != 0)))
  {
    ctx_c->f_0 = item->f_b;
    ctx_c->f_1 = item->f_c;
    ctx_c->f_2 = item->f_d;
    ctx_c->f_3 = item->f_18_u8;
    if (item->f_18 == '\0')
    {
      ctx_c->f_3 = 100;
      slot = item->f_13;
    }
    else
    {
      slot = item->f_13;
    }
    ctx_c->f_5 = slot;
    ctx_c->f_8 = item->f_9;
    ctx_c->f_9 = item->f_a;
    ctx_c->f_a = item->f_14;
    ctx_c->f_c = item->f_15;
    ctx_c->f_d = item->f_16;
    ctx_c->f_e = item->f_17;
  }
  return outcome;
}
