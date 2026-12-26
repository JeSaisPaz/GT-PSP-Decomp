/* GT PSP EBOOT 0x0025a4e0 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025a4e0(R4uObj_0025a4e0_value *value, u8 *object2, u32 value3, R4uObj_0025a4e0_object4 *object4)
{
  u64 code;
  R4uFrame_0025a4e0 frame;
  s32 state;
  u32 result;
  u32 result2;
  R4uObj_0025a4e0_ptr *entry;
  u32 result3;
  u64 result4;
  u64 result5;
  u64 result6;
  u32 result7;
  (void) value3;
  result3 = value->f_1c;
  result2 = value->f_18;
  state = r4u_callee_0036ae4c(result2, result3, 0, 0);
  if (state < 1)
  {
    result4 = r4u_callee_0036ae80(((result2 & 1) | (result3 << 0x1f)) | (result2 >> 1), result3 >> 1);
    result = (u32) (((u64) result4) >> 0x20);
    result4 = r4u_callee2_0036d328((s32) result4, result, (s32) result4, result);
  }
  else
  {
    result4 = r4u_callee_0036ae80(result2, result3);
  }
  entry = GT_LOAD_P(R4uObj_0025a4e0_ptr, object4->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac080);
    state = 0;
  }
  else
  {
    (void) state;
  }
  result5 = GT_LOAD_FN(R4uVfn_0025a4e0_1, GT_LOAD_P(R4uVt_0025a4e0_ptr, entry->f_0)->f_50)(entry);
  result = (u32) (result5 >> 0x20);
  result7 = (u32) result5;
  state = r4u_callee_0036ae4c(result7, result, 0, 0);
  if (state < 1)
  {
    result6 = r4u_callee_0036ae80((result7 & 1) | ((u32) (result5 >> 1)), (s32) ((result5 >> 1) >> 0x20));
    result = (u32) (((u64) result6) >> 0x20);
    result6 = r4u_callee2_0036d328((s32) result6, result, (s32) result6, result);
  }
  else
  {
    result6 = r4u_callee_0036ae80(result7, result);
  }
  result4 = r4u_callee_0036283c((s32) result4, (s32) (((u64) result4) >> 0x20), (s32) result6, (s32) (((u64) result6) >> 0x20));
  code = r4u_callee_0036b1b8((s32) result4, (s32) (((u64) result4) >> 0x20));
  r4u_callee_00259ee8(frame.f_30, 0, (u32) code, (u32) (code >> 32));
  if (((void *) object2) != frame.f_30)
  {
    r4u_callee_00257ad8(object2, frame.f_30[0]);
  }
  return r4u_callee2_002579ec(frame.f_30);
}
