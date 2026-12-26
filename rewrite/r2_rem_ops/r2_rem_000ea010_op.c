/* GT PSP EBOOT 0x000ea010 - timer countdown and pending event flush */
#include "r2_rem_ops.h"

void r2_rem_000ea010_op(R2RemE9Obj *self)
{
  s32 remaining;
  u8 pending;

  if (self->countdown_518 == 0)
  {
    if (self->f_548 != (u32)-1 && self->f_548 == self->f_54c && self->f_124 != 0)
      GT_LOAD_FN(GtFn_R2RemE9Vt_f_64, GT_LOAD_P(R2RemE9Vt, self->vtable_0)->f_64)(self, GT_LOAD_P(void, self->f_120_ptr), self->f_124);
    r2_ext_003304e0(gt_u32_from_ptr(self->lock_1c8));
    if (self->byte_528 == 0)
      pending = self->byte_529;
    else
    {
      GT_LOAD_FN(GtFn_R2RemE9Vt_f_74, GT_LOAD_P(R2RemE9Vt, self->vtable_0)->f_74)(self, -1);
      self->byte_528 = 0;
      pending = self->byte_529;
    }
    if (pending != 0)
    {
      if (GT_LOAD_FN(GtFn_R2RemE9Obj_cb_1f0, self->cb_1f0) == 0)
        self->byte_529 = 0;
      else
      {
        GT_LOAD_FN(GtFn_R2RemE9Obj_cb_1f0, self->cb_1f0)((s16)self->event_178.f_0, self->f_1f4);
        self->byte_529 = 0;
      }
    }
    r2_ext_0033057c(self->lock_1c8);
    self->countdown_518 = 0x3c;
  }
  else
  {
    remaining = self->countdown_518 - 1;
    self->countdown_518 = remaining;
    if (remaining < 4)
    {
      r2_ext_000e8f3c(self, remaining % 4);
      r2_ext_000e8fb0(self, self->countdown_518 % 4);
    }
    if ((self->countdown_518 & 1U) != 0)
      r2_ext_000e9eb4(self);
  }
}
