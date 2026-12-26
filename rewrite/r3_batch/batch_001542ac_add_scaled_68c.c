/* GT PSP EBOOT 0x001542AC - add table+0x141C * x * owner+0x610 to owner+0x68C. */
#include "r3_batch.h"

void batch_001542ac_add_scaled_68c(float x, R3CarStateSetup *self)
{
  R3CarPhysics *object = GT_LOAD_P(R3CarPhysics, self->owner);
  const R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->setup);
  u32 kind = spec->kind_140F;
  u32 mask = (1u << (kind & 31u)) & 0x166u;
  if ((!(kind < 9u)) || (mask == 0u))
    return;
  object->field_68C = gt_fpu_add(object->field_68C, gt_fpu_mul(gt_fpu_mul(spec->value_141C, x), object->value_610));
}

