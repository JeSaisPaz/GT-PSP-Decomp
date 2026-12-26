/* GT PSP EBOOT 0x0029e3a8 - leaf helper */
#include "r5u_core.h"

void *r5u_core_0029e3a8(void *value, R5uObj_0029e3a8_object2 *object2)
{
  R5uFrame_0029e3a8 frame;
  R5uObj_0029e3a8_ptr *entry;
  entry = GT_LOAD_P(R5uObj_0029e3a8_ptr, object2->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aeb50);
  }
  r5u_callee_0027f160(frame.f_20, GT_LOAD_FN(R5uVfn_0029e3a8_1, GT_LOAD_P(R5uVt_0029e3a8_ptr, entry->f_0)->f_40)(entry));
  r5u_callee2_00257a78(value, frame.f_20);
  r5u_callee_002579ec(frame.f_20);
  return value;
}
