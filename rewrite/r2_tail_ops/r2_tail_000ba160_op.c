/* GT PSP EBOOT 0x000ba160 - polygon record advance/select helper */
#include "r2_tail_ops.h"

void r2_tail_000ba160_op(R2TailObj_000ba160 *self)
{
  R2TailState_000ba160 *state = GT_LOAD_P(R2TailState_000ba160, self->state);
  R2TailBuffer_000ba160 buffer;
  R2TailEntry_000ba160 *entry;
  u8 *code;
  s32 index;
  s32 key;
  u32 query;
  u8 kind;

  r2_fn_000c10b8(&buffer, self->source, state->f_10);
  r2_fn_000b757c(state);
  index = (s32) state->f_11 - 1;
  if (index < 0)
    index = (s32) (((u32) index) + buffer.length);
  entry = (R2TailEntry_000ba160 *) r2_fn_000c10c4(&buffer, index);
  if (-0x7f < entry->f_2)
  {
    state->f_12 = state->f_13;
    state->f_18 = state->f_1c;
  }
  query = state->f_11;
  if (buffer.length == query)
    query = 0;
  key = r2_fn_000c1324(&buffer, (s32) query);
  code = (u8 *) r2_fn_000c10c4(&buffer, key);
  kind = *code;
  state->f_13 = kind;
  if (kind == 0)
  {
    state->f_1c = GT_LOAD_P(R2TailOwner_000ba160, self->owner)->f_1360;
  }
  else if (kind < 3)
  {
    state->f_1c = r2_fn_000b9ee0(self, key);
  }
}
