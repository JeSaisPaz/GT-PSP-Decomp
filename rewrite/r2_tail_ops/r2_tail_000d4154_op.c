/* GT PSP EBOOT 0x000d4154 - initialize race state copy */
#include "r2_tail_ops.h"

u32 r2_tail_000d4154_op(R2TailObj_000d4154 *self)
{
  if (r2_fn_000d5fac(self) != 0)
  {
    if (r2_fn_0015e4fc(&self->field_6a4) != 0)
    {
      self->f_6c0 = r2_fn_000d1e80(&self->data_4);
      r2_fn_000fa2b4(self->f_14);
      r2_fn_00324c74(&self->field_6cc);
      return 1;
    }
  }
  return 0;
}
