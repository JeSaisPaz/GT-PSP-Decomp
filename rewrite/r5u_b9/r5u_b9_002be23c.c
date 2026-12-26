/* GT PSP EBOOT 0x002be23c - feed table records into the installed sink. */
#include "r5u_b9.h"

void r5u_b9_002be23c(R5uB9State_002be23c *state)
{
  u32 flags;
  R5uB9Table_002be23c *table;

  flags = state->f_20;
  if ((flags & 1) != 0 || GT_LOAD_P(R5uB9Sink_002be23c, state->f_8) == 0)
  {
    return;
  }
  table = GT_LOAD_P(R5uB9Table_002be23c, state->f_c);
  if (table == 0)
  {
    return;
  }
  state->f_20 = flags | 1;
  if (table->f_2 != 0)
  {
    R5uB9Record_002be23c *record;
    u32 index;
    record = (R5uB9Record_002be23c *)((u8 *)table + table->f_0);
    index = 0;
    do
    {
      R5uB9Local_002be23c local;
      r5u_callee_002be6a4(&local, record);
      index++;
      GT_LOAD_FN(GtFn_R5uB9SinkVt_002be23c_f_18, GT_LOAD_P(R5uB9SinkVt_002be23c, GT_LOAD_P(R5uB9Sink_002be23c, state->f_8)->f_0)->f_18)(GT_LOAD_P(R5uB9Sink_002be23c, state->f_8), &local);
      r5u_callee_002be6b4(&local);
      record = (R5uB9Record_002be23c *)((u8 *)record + record->f_6);
    } while (((s32) index) < ((s32) ((u32)GT_LOAD_P(R5uB9Table_002be23c, state->f_c)->f_2)));
  }
}
