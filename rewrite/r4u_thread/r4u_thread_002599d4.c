/* GT PSP EBOOT 0x002599d4 - leaf helper */
#include "r4u_thread.h"

u64 r4u_thread_002599d4(R4uObj_002599d4_value *value)
{
  s32 state;
  u32 result;
  u32 result2;
  u32 result3;
  u64 result4;
  result3 = value->f_1c;
  result2 = value->f_18;
  state = r4u_callee_0036ae4c(result2, result3, 0, 0);
  if (state < 1)
  {
    result4 = r4u_callee_0036ae80(((result2 & 1) | (result3 << 0x1f)) | (result2 >> 1), result3 >> 1);
    result = (u32) (((u64) result4) >> 0x20);
    return r4u_callee_0036d328((s32) result4, result, (s32) result4, result);
  }
  else
  {
    return r4u_callee2_0036ae80(result2, result3);
  }
}
