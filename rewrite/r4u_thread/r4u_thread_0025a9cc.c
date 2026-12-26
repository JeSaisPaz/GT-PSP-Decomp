/* GT PSP EBOOT 0x0025a9cc - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025a9cc(R4uObj_0025a9cc_value *value, u8 *object2, u32 value3, R4uObj_0025a9cc_object4 *object4)
{
  R4uFrame_0025a9cc frame;
  u32 state;
  u32 result;
  R4uObj_0025a9cc_ptr *entry;
  u32 state2;
  u32 state3;
  u64 result2;
  (void) value3;
  entry = GT_LOAD_P(R4uObj_0025a9cc_ptr, object4->f_0);
  state2 = value->f_18;
  state3 = value->f_1c;
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac080);
  }
  result2 = GT_LOAD_FN(R4uVfn_0025a9cc_1, GT_LOAD_P(R4uVt_0025a9cc_ptr, entry->f_0)->f_50)(entry);
  state = (u32) (((u64) result2) >> 0x20);
  result = 0;
  if ((state3 <= state) && ((state != state3) || (state2 <= ((u32) result2))))
  {
    result = 1;
  }
  r4u_callee_00293a6c(frame.f_30, result);
  if (((void *) object2) != frame.f_30)
  {
    r4u_callee_00257ad8(object2, frame.f_30[0]);
  }
  return r4u_callee2_002579ec(frame.f_30);
}
