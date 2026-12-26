/* GT PSP EBOOT 0x000e9d5c - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"

void r2_tail_000e9d5c_op(GenObj_t15_arg0_1c974c *arg, u32 arg_b, GenObj_t15_arg2_7ccd7f *ctx_c)
{
  u32 slot;
  s32 index;
  u32 slot_b;
  s32 status;
  u32 slot_c;
  u32 slot_d;
  u32 slot_e;
  u32 slot_f;
  s32 *ref;
  ref = &arg->f_4e8;
  while (1)
  {
    if ((*ref) == 0)
    {
      *ref = 3;
      do
      {
        index = arg->f_4f0;
        status = arg->f_4f0;
        if (index == status)
        {
          arg->f_4f0 = GenSrem(index + 1, 4);
        }
      }
      while (status != index);
      arg = (((void *)( arg))) + (index * 0x28);
      if (arg->f_28 == 0)
      {
        arg->f_4 = arg_b;
        slot_f = ctx_c->f_18;
        slot = ctx_c->f_4;
        slot_b = ctx_c->f_8;
        slot_c = ctx_c->f_c;
        slot_d = ctx_c->f_10;
        slot_e = ctx_c->f_14;
        arg->f_8 = ctx_c->f_0;
        arg->f_c = slot;
        arg->f_10 = slot_b;
        arg->f_14 = slot_c;
        arg->f_18 = slot_d;
        arg->f_1c = slot_e;
        arg->f_20 = slot_f;
        arg->f_24 = 0x3c;
        arg->f_28_u32 = 1;
        if ((*ref) == 3)
        {
          *ref = 0;
        }
      }
      return;
    }
    if (arg->f_4e8 == 4)
      break;
    r2_fn_0032a2b8(500);
  }

  return;
}
