/* GT PSP EBOOT 0x000edae8 - integrate a gain-driven value and flush the pending amount */
#include "r2_tail_ops.h"
void r2_tail_000edae8_op(float value, R2TailAccumObj *obj)
{
  float delta = 0.0f;
  value = gt_fpu_mul(obj->gain_9bc, value);
  if (obj->peak_9c0 < value)
  {
    delta = gt_fpu_sub(value, obj->peak_9c0);
    obj->peak_9c0 = value;
  }
  delta = gt_fpu_add(delta, obj->pending_9b8);
  if (0.0f < delta)
  {
    r2_ext_000f1df0(delta, &obj->part_844);
    obj->pending_9b8 = 0.0f;
  }
}

