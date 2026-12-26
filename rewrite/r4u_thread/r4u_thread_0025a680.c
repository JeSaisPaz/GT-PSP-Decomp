/* GT PSP EBOOT 0x0025a680 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025a680(R4uObj_0025a680_value *value, u8 *object2, u32 value3, R4uObj_0025a680_object4 *object4)
{
  R4uFrame_0025a680 frame;
  s64 state;
  R4uObj_0025a680_ptr *entry;
  s64 state2;
  (void) value3;
  entry = GT_LOAD_P(R4uObj_0025a680_ptr, object4->f_0);
  state = value->f_18;
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac080);
  }
  state2 = GT_LOAD_FN(R4uVfn_0025a680_1, GT_LOAD_P(R4uVt_0025a680_ptr, entry->f_0)->f_50)(entry);
  r4u_callee_00293a6c(frame.f_30, state2 == state);
  if (((void *) object2) != frame.f_30)
  {
    r4u_callee_00257ad8(object2, frame.f_30[0]);
  }
  return r4u_callee2_002579ec(frame.f_30);
}
