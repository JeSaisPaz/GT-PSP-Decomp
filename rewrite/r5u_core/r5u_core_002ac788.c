/* GT PSP EBOOT 0x002ac788 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002ac788(R5uObj_002ac788_value *value, u8 *object2, u32 value3, R5uObj_002ac788_object4 *object4)
{
  R5uFrame_002ac788 frame;
  u16 word;
  s32 result;
  R5uObj_002ac788_ptr *entry;
  float fvalue;
  (void) value3;
  word = value->f_14;
  entry = GT_LOAD_P(R5uObj_002ac788_ptr, object4->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afa78);
  }
  result = GT_LOAD_FN(R5uVfn_002ac788_1, GT_LOAD_P(R5uVt_002ac788_ptr, entry->f_0)->f_48)(entry);
  fvalue = (float) r5u_callee_00363720(gt_fpu_cvt_s_w((s32) word), gt_fpu_cvt_s_w(result));
  r5u_callee_00281b1c(frame.f_30, gt_fpu_trunc_w(fvalue));
  if (((void *) object2) != frame.f_30)
  {
    r5u_callee_00257ad8(object2, frame.f_30[0]);
  }
  return r5u_callee_002579ec(frame.f_30);
}

