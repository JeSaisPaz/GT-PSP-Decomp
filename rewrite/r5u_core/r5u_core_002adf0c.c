/* GT PSP EBOOT 0x002adf0c - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002adf0c(R5uObj_002adf0c_value *value, u8 *object2, u32 value3, R5uObj_002adf0c_object4 *object4)
{
  R5uFrame_002adf0c frame;
  u8 word;
  s32 result;
  R5uObj_002adf0c_ptr *entry;
  float fvalue;
  u32 result2;
  (void) value3;
  word = value->f_14;
  entry = GT_LOAD_P(R5uObj_002adf0c_ptr, object4->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afaf0);
  }
  result = GT_LOAD_FN(R5uVfn_002adf0c_1, GT_LOAD_P(R5uVt_002adf0c_ptr, entry->f_0)->f_44)(entry);
  fvalue = (float) r5u_callee_00363720(gt_fpu_cvt_s_w((s32) word), gt_fpu_cvt_s_w(result));
  result2 = (u32) gt_fpu_trunc_w(fvalue);
  if (2.1474836e+09f <= fvalue)
  {
    result2 = gt_fpu_trunc_w(gt_fpu_sub(fvalue, 2.1474836e+09f)) | 0x80000000;
  }
  r5u_callee_00281b1c(frame.f_30, result2);
  if (((void *) object2) != frame.f_30)
  {
    r5u_callee_00257ad8(object2, frame.f_30[0]);
  }
  return r5u_callee_002579ec(frame.f_30);
}

