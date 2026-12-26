/* GT PSP EBOOT 0x0029f6dc - leaf helper */
#include "r5u_core.h"

u32 r5u_core_0029f6dc(u8 *object, u32 value2, R5uObj_0029f6dc_object3 *object3)
{
  R5uFrame_0029f6dc frame;
  R5uObj_0029f6dc_ptr *entry;
  float result;
  float result2;
  (void) value2;
  entry = GT_LOAD_P(R5uObj_0029f6dc_ptr, object3->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aebb8);
  }
  result = GT_LOAD_FN(R5uVfn_0029f6dc_1, GT_LOAD_P(R5uVt_0029f6dc_ptr, entry->f_0)->f_54)(entry);
  result2 = r5u_callee_00362e88(result);
  r5u_callee_00283eec(frame.f_20, result2);
  if (((void *) object) != frame.f_20)
  {
    r5u_callee_00257ad8(object, frame.f_20[0]);
  }
  return r5u_callee_002579ec(frame.f_20);
}
