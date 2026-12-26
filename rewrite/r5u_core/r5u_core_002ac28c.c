/* GT PSP EBOOT 0x002ac28c - leaf helper */
#include "r5u_core.h"

void *r5u_core_002ac28c(void *value, u32 value2, R5uObj_002ac28c_object3 *object3)
{
  R5uFrame_002ac28c frame;
  u32 result;
  R5uObj_002ac28c_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(R5uObj_002ac28c_ptr, object3->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afa78);
  }
  result = GT_LOAD_FN(R5uVfn_002ac28c_1, GT_LOAD_P(R5uVt_002ac28c_ptr, entry->f_0)->f_48)(entry);
  r5u_callee_002ac22c(frame.f_20, result);
  r5u_callee2_00257a78(value, frame.f_20);
  r5u_callee_002579ec(frame.f_20);
  return value;
}
