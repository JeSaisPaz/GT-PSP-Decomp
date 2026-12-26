/* GT PSP EBOOT 0x00259950 - leaf helper */
#include "r4u_thread.h"

float r4u_thread_00259950(R4uObj_00259950_value *value)
{
  s32 state;
  u32 result;
  u32 result2;
  float fvalue;
  result2 = value->f_1c;
  result = value->f_18;
  state = r4u_callee_0036ae4c(result, result2, 0, 0);
  if (state < 1)
  {
    fvalue = (float) r4u_callee_0036af68(((result & 1) | (result2 << 0x1f)) | (result >> 1), result2 >> 1);
    fvalue = fvalue + fvalue;
  }
  else
  {
    fvalue = (float) r4u_callee_0036af68(result, result2);
  }
  return fvalue;
}
