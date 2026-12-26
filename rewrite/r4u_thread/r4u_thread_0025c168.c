/* GT PSP EBOOT 0x0025c168 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025c168(R4uObj_0025c168_value *value, u8 *object2, u32 value3, R4uObj_0025c168_object4 *object4)
{
  R4uFrame_0025c168 frame;
  s32 state;
  R4uObj_0025c168_ptr *entry;
  s32 state2;
  (void) value3;
  entry = GT_LOAD_P(R4uObj_0025c168_ptr, object4->f_0);
  state2 = value->f_14;
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac0f8);
  }
  state = GT_LOAD_FN(R4uVfn_0025c168_1, GT_LOAD_P(R4uVt_0025c168_ptr, entry->f_0)->f_4c)(entry);
  r4u_callee_00293a6c(frame.f_20, state2 != state);
  if (((void *) object2) != frame.f_20)
  {
    r4u_callee_00257ad8(object2, frame.f_20[0]);
  }
  return r4u_callee2_002579ec(frame.f_20);
}
