/* GT PSP EBOOT 0x000eef90 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000eef90_op(u32 arg, GenObj_t14_arg1_c76783 *ctx_b, GenObj_t14_arg2_0e669a *ctx_c, u32 arg_d, u32 arg_e, s32 arg_f)
{
  u32 *ref;
  u32 *ref_b;
  GenObj_t14_000eef90_ptr3 *item;
  s32 index;
  u32 slot;
  float fvalue;
  (void) arg;
  ref_b = r2_fn_a_003510e0(arg_f * 0x18);
  index = 0;
  item = ((void *)( ref_b));
  if (arg_f < 1)
  {
    label_1:
    r2_fn_003515f8(ref_b);

    r2_fn_003516a0(0, 0, 0x103, 0, 3, 0x103);
    r2_fn_00351588(4, arg_f);
    return;
  }
  do
  {
    fvalue = ctx_c->f_0;
    slot = arg_d;
    while (1)
    {
      index = index + 1;
      item->f_0 = fvalue;
      fvalue = ctx_c->f_4;
      item->f_8 = slot;
      ctx_c = (((void *)( ctx_c))) + 8;
      item->f_4 = fvalue;
      item->f_c = ctx_b->f_0;
      item->f_10 = ctx_b->f_4;
      ref = ((void *)( (&ctx_b->f_8)));
      ctx_b = (((void *)( ctx_b))) + 0xc;
      item->f_14 = *ref;
      item = (((void *)( item))) + 0x18;
      if (arg_f == index)
        goto label_1;
      if (index < 2)
        break;
      fvalue = ctx_c->f_0;
      slot = arg_e;
    }

  }
  while (1);
}
