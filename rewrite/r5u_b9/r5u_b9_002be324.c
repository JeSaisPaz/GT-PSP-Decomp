/* GT PSP EBOOT 0x002be324 - advance table cursor by delta and notify sink at record boundaries. */
#include "r5u_b9.h"

void r5u_b9_002be324(R5uB9State_002be23c *state, s32 delta)
{
  R5uB9Record_002be23c *record;
  s32 position;

  if (r5u_callee_002be230(state) == 0)
  {
    return;
  }
  record = GT_LOAD_P(R5uB9Record_002be23c, state->f_10);
  if (record == 0)
  {
    record = (R5uB9Record_002be23c *)((u8 *)GT_LOAD_P(R5uB9Table_002be23c, state->f_c) + GT_LOAD_P(R5uB9Table_002be23c, state->f_c)->f_4);
  }
  position = state->f_24 + delta;
  state->f_24 = position;
  while (record->f_0 != 0x454f434du)
  {
    s32 previous;
    s32 limit;
    previous = position;
    limit = (s32)((u32)record->f_4 << 16);
    if (state->f_28 < limit)
    {
      if (position < limit)
      {
        break;
      }
      if (GT_LOAD_P(R5uB9Sink_002be23c, state->f_8) != 0)
      {
        R5uB9Local_002be23c local;
        r5u_callee_002be6a4(&local, record);
        GT_STORE_P(state->f_14 , &local);
        GT_LOAD_FN(GtFn_R5uB9SinkVt_002be23c_f_1c, GT_LOAD_P(R5uB9SinkVt_002be23c, GT_LOAD_P(R5uB9Sink_002be23c, state->f_8)->f_0)->f_1c)(GT_LOAD_P(R5uB9Sink_002be23c, state->f_8), state, &local);
        GT_STORE_P(state->f_14 , 0);
        r5u_callee_002be6b4(&local);
        previous = state->f_24;
      }
    }
    if (position == previous)
    {
      GT_STORE_P(state->f_10 , record);
      record = (R5uB9Record_002be23c *)((u8 *)record + record->f_6);
      position = previous;
    }
    else
    {
      record = (R5uB9Record_002be23c *)((u8 *)GT_LOAD_P(R5uB9Table_002be23c, state->f_c) + GT_LOAD_P(R5uB9Table_002be23c, state->f_c)->f_4);
      position = previous;
    }
  }
  state->f_28 = position;
}
