/* GT PSP EBOOT 0x0029faf8 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_0029faf8(u8 *object, u32 value2, R5uObj_0029faf8_object3 *object3)
{
  R5uFrame_0029faf8 frame;
  R5uObj_0029faf8_ptr *entry;
  float fvalue;
  float fvalue2;
  float fvalue3;
  (void) value2;
  entry = GT_LOAD_P(R5uObj_0029faf8_ptr, object3->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aebb8);
  }
  fvalue = (float) GT_LOAD_FN(R5uVfn_0029faf8_1, GT_LOAD_P(R5uVt_0029faf8_ptr, entry->f_0)->f_54)(entry);
  entry = GT_LOAD_P(R5uObj_0029faf8_ptr, object3->f_4);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aebb8);
  }
  fvalue2 = (float) GT_LOAD_FN(R5uVfn_0029faf8_1, GT_LOAD_P(R5uVt_0029faf8_ptr, entry->f_0)->f_54)(entry);
  entry = GT_LOAD_P(R5uObj_0029faf8_ptr, object3->f_8);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aebb8);
  }
  fvalue3 = (float) GT_LOAD_FN(R5uVfn_0029faf8_1, GT_LOAD_P(R5uVt_0029faf8_ptr, entry->f_0)->f_54)(entry);
  r5u_callee2_00283eec(frame.f_30, gt_fpu_add(fvalue, gt_fpu_mul(fvalue3, gt_fpu_sub(fvalue2, fvalue))));
  if (((void *) object) != frame.f_30)
  {
    r5u_callee_00257ad8(object, frame.f_30[0]);
  }
  return r5u_callee_002579ec(frame.f_30);
}

