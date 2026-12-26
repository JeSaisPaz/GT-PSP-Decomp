/* GT PSP EBOOT 0x0025b800 - leaf helper */
#include "r4u_rest.h"

u8 r4u_rest_0025b800(void *value, R4uObj_0025b800_object2 *object2, u32 value3, u32 value4)
{
  R4uFrame_0025b800 frame;
  u32 result;
  void *handle;
  void *handle2;
  handle2 = GT_LOAD_P(void, object2->f_0);
  handle = 0;
  if (handle2 != 0)
  {
    result = r4u_callee_0025b374(value, 0);
    handle = r4u_callee_00272f20(handle2, result);
    if (handle == 0)
    {
      r4u_callee_0029e420(frame.f_30, object2);
      if (frame.f_30[0] != 0)
      {
        r4u_callee2_00257ad8(value, frame.f_30[0]);
      }
      r4u_callee2_002579ec(frame.f_30);
      return frame.f_30[0] != 0;
    }
    handle = handle2;
  }
  r4u_call4_00257ad8(value, handle, value3, value4);
  return 1;
}
