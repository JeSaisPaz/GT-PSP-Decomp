/* GT PSP EBOOT 0x0029e330 - leaf helper */
#include "r5u_core.h"

void *r5u_core_0029e330(void *value, R5uObj_0029e330_object2 *object2)
{
  u64 code;
  R5uFrame_0029e330 frame;
  R5uObj_0029e330_ptr *entry;
  entry = GT_LOAD_P(R5uObj_0029e330_ptr, object2->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aeb50);
  }
  code = GT_LOAD_FN(R5uVfn_0029e330_1, GT_LOAD_P(R5uVt_0029e330_ptr, entry->f_0)->f_50)(entry);
  r5u_callee_00259ee8(frame.f_20, 0, (u32) code, (u32) (code >> 32));
  r5u_callee2_00257a78(value, frame.f_20);
  r5u_callee_002579ec(frame.f_20);
  return value;
}
