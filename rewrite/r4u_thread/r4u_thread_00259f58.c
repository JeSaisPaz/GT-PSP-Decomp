/* GT PSP EBOOT 0x00259f58 - leaf helper */
#include "r4u_thread.h"

void *r4u_thread_00259f58(void *value, u32 value2, R4uObj_00259f58_object3 *object3)
{
  u64 code;
  R4uFrame_00259f58 frame;
  R4uObj_00259f58_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(R4uObj_00259f58_ptr, object3->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac080);
  }
  code = GT_LOAD_FN(R4uVfn_00259f58_1, GT_LOAD_P(R4uVt_00259f58_ptr, entry->f_0)->f_50)(entry);
  r4u_callee_00259ee8(frame.f_20, 0, (u32) code, (u32) (code >> 32));
  r4u_callee_00257a78(value, frame.f_20);
  r4u_callee2_002579ec(frame.f_20);
  return value;
}
