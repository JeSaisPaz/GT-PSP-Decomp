/* GT PSP EBOOT 0x0024dd94 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024dd94(void *value, R4uObj_0024dd94_object2 *object2)
{
  R4uFrame_0024dd94 frame;
  u32 result;
  void *handle;
  void *handle2;
  handle2 = GT_LOAD_P(void, object2->f_0);
  handle = 0;
  if (handle2 != 0)
  {
    result = r4u_callee_0024dc88(value, 0);
    handle = r4u_callee_00272f20(handle2, result);
    if (handle == 0)
    {
      r4u_callee_00272aa0(frame.f_30);
      if (frame.f_30[0] != 0)
      {
        r4u_callee_00257ad8(value, frame.f_30[0]);
      }
      r4u_callee_002579ec(frame.f_30);
      return (u8) (frame.f_30[0] != 0);
    }
    handle = GT_LOAD_P(void, object2->f_0);
  }
  r4u_callee2_00257ad8(value, handle);
  return (u8) (1);
}
