/* GT PSP EBOOT 0x0013C120 - turns = trunc(owner float +0x590 * 60 / 2pi), store half +0x58E. */
#include "r3_batch.h"

u32 batch_0013c120_turns_from_590(R3CarHolder *self)
{
  R3CarPhysics *object = GT_LOAD_P(R3CarPhysics, self->car);
  float scaled = gt_fpu_mul(object->value_590, 60.0f);
  float turns = gt_fpu_div(scaled, r3b_bitsf(0x40C90FDBu));
  s32 whole = r3b_trunc(turns);
  object->half_58E = (s16) ((u16) ((u32) whole));
  return (u32) whole;
}

