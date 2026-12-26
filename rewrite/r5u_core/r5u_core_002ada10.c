/* GT PSP EBOOT 0x002ada10 - leaf helper */
#include "r5u_core.h"

void *r5u_core_002ada10(void *value, u32 value2, R5uObj_002ada10_object3 *object3)
{
  R5uFrame_002ada10 frame;
  u32 result;
  R5uObj_002ada10_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(R5uObj_002ada10_ptr, object3->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afaf0);
  }
  result = GT_LOAD_FN(R5uVfn_002ada10_1, GT_LOAD_P(R5uVt_002ada10_ptr, entry->f_0)->f_44)(entry);
  r5u_callee_002ad9b0(frame.f_20, result);
  r5u_callee2_00257a78(value, frame.f_20);
  r5u_callee_002579ec(frame.f_20);
  return value;
}
