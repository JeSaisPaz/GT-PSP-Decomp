/* GT PSP EBOOT 0x00296ba0 - leaf helper */
#include "r5u_core.h"

void r5u_core_00296ba0(R5uObj_00296ba0_value *value, R5uObj_00296ba0_object2 *object2)
{
  R5uFrame_00296ba0 frame;
  s32 offset;
  R5uObj_00296ba0_ptr *entry;
  s32 offset2;
  s32 state;
  r5u_callee_00272aa0(frame.f_30);
  state = (value->f_18 - value->f_14) >> 2;
  offset2 = 0;
  if (0 < state)
  {
    entry = GT_LOAD_P(R5uObj_00296ba0_ptr, object2->f_0);
    while (1)
    {
      if (entry == 0)
      {
        r5u_callee_00257b7c(r5u_str_004ae328);
      }
      offset = offset2 * 4;
      offset2 = offset2 + 1;
      GT_LOAD_FN(R5uVfn_00296ba0_1, GT_LOAD_P(R5uVt_00296ba0_ptr, entry->f_0)->f_cc)(entry, frame.f_30, 1, value->f_14 + offset);
      if (state == offset2)
        break;
      entry = GT_LOAD_P(R5uObj_00296ba0_ptr, object2->f_0);
    }

  }
  r5u_callee_002579ec(frame.f_30);
  return;
}
