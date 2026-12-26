/* GT PSP EBOOT 0x001249d0 - request state transition */
#include "r2_call_ops.h"

void r2_call_001249d0_op(u32 value, s32 value2)
{
  s32 state;
  GenObj_mech_co_001249d0_tmp *handle;

  state = r2_fn_000d0c9c(gt_ptr_from_u32((u32) (value2 + 4)));
  if (state == 0)
    return;
  state = (s32) r2_fn_001233b4((s32) value);
  if (state == 0)
    return;
  state = (s32) r2_fn_001237bc(value);
  if (state == 0)
    return;
  state = r2_fn_001235a8((s32) value);
  if (state < 0)
    return;
  handle = r2_fn_000d65f4(value2, state);
  if (handle == 0)
    return;
  if ((float) handle->f_10 != 0.0f)
    return;
  r2_fn_001241e4((s32) value, 0);
}
