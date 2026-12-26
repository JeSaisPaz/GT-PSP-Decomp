/* GT PSP EBOOT 0x0025baec - leaf helper */
#include "r4u_thread.h"

void *r4u_thread_0025baec(void *value, u32 value2, R4uObj_0025baec_object3 *object3)
{
  R4uFrame_0025baec frame;
  u32 result;
  R4uObj_0025baec_ptr *entry;
  (void) value2;
  entry = GT_LOAD_P(R4uObj_0025baec_ptr, object3->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac0f8);
  }
  result = GT_LOAD_FN(R4uVfn_0025baec_1, GT_LOAD_P(R4uVt_0025baec_ptr, entry->f_0)->f_4c)(entry);
  r4u_callee_0025ba8c(frame.f_20, result);
  r4u_callee_00257a78(value, frame.f_20);
  r4u_callee2_002579ec(frame.f_20);
  return value;
}
