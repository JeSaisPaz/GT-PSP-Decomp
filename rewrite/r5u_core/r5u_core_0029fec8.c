/* GT PSP EBOOT 0x0029fec8 - leaf helper */
#include "r5u_core.h"
#include "../include/gt_fpu.h"

u32 r5u_core_0029fec8(u8 *object, u32 value2, R5uObj_0029fec8_object3 *object3)
{
  R5uFrame_0029fec8 frame;
  R5uObj_0029fec8_ptr *entry;
  u32 result;
  float result2;
  (void) value2;
  entry = GT_LOAD_P(R5uObj_0029fec8_ptr, object3->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aebb8);
  }
  result = gt_fpu_bits(GT_LOAD_FN(R5uVfn_0029fec8_1, GT_LOAD_P(R5uVt_0029fec8_ptr, entry->f_0)->f_54)(entry));
  result2 = r5u_callee_00362684(gt_fpu_from_bits(result));
  r5u_callee_00283eec(frame.f_20, result2);
  if (((void *) object) != frame.f_20)
  {
    r5u_callee_00257ad8(object, frame.f_20[0]);
  }
  return r5u_callee_002579ec(frame.f_20);
}
