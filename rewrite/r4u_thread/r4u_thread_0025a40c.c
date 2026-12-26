/* GT PSP EBOOT 0x0025a40c - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025a40c(R4uObj_0025a40c_value *value, u8 *object2, u32 value3, R4uObj_0025a40c_object4 *object4)
{
  u64 code;
  R4uFrame_0025a40c frame;
  R4uObj_0025a40c_ptr *entry;
  u32 result;
  u32 result2;
  u64 result3;
  (void) value3;
  entry = GT_LOAD_P(R4uObj_0025a40c_ptr, object4->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac080);
  }
  GT_LOAD_FN(R4uVfn_0025a40c_1, GT_LOAD_P(R4uVt_0025a40c_ptr, entry->f_0)->f_50)(entry);
  entry = GT_LOAD_P(R4uObj_0025a40c_ptr, object4->f_0);
  result = value->f_18;
  result2 = value->f_1c;
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac080);
  }
  result3 = GT_LOAD_FN(R4uVfn_0025a40c_1, GT_LOAD_P(R4uVt_0025a40c_ptr, entry->f_0)->f_50)(entry);
  code = r4u_callee_0036c8c4(result, result2, (s32) result3, (s32) (((u64) result3) >> 0x20));
  r4u_callee_00259ee8(frame.f_30, 0, (u32) code, (u32) (code >> 32));
  if (((void *) object2) != frame.f_30)
  {
    r4u_callee_00257ad8(object2, frame.f_30[0]);
  }
  return r4u_callee2_002579ec(frame.f_30);
}
