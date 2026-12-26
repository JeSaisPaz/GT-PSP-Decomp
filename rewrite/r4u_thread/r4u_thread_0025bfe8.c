/* GT PSP EBOOT 0x0025bfe8 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025bfe8(R4uObj_0025bfe8_value *value, u8 *object2, u32 value3, R4uObj_0025bfe8_object4 *object4)
{
  R4uFrame_0025bfe8 frame;
  u32 result;
  u32 result2;
  s32 word;
  R4uObj_0025bfe8_ptr *entry;
  float fvalue;
  (void) value3;
  result = value->f_14;
  entry = GT_LOAD_P(R4uObj_0025bfe8_ptr, object4->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac0f8);
    word = 0;
  }
  else
  {
    (void) word;
  }
  result2 = GT_LOAD_FN(R4uVfn_0025bfe8_1, GT_LOAD_P(R4uVt_0025bfe8_ptr, entry->f_0)->f_4c)(entry);
  fvalue = (float) r4u_callee_00363720((float) result, (float) result2);
  result = (u32) fvalue;
  if (2.1474836e+09f <= fvalue)
  {
    result = ((s32) (fvalue - 2.1474836e+09f)) | 0x80000000;
  }
  r4u_callee_0025ba8c(frame.f_30, result);
  if (((void *) object2) != frame.f_30)
  {
    r4u_callee_00257ad8(object2, frame.f_30[0]);
  }
  return r4u_callee2_002579ec(frame.f_30);
}
