/* GT PSP EBOOT 0x00251984 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00251984(void *value, R4uObj_00251984_object2 *object2)
{
  R4uFrame_00251984 frame;
  u32 result;
  void *handle;
  void *handle2;
  handle2 = GT_LOAD_P(void, object2->f_0);
  handle = 0;
  if (handle2 != 0)
  {
    result = r4u_callee_00251878(value, 0);
    handle = r4u_callee_00272f20(handle2, result);
    if (handle == 0)
    {
      r4u_callee_00272aa0(frame.f_30);
      if (frame.f_30[0] != 0)
      {
        r4u_callee2_00257ad8(value, frame.f_30[0]);
      }
      r4u_callee2_002579ec(frame.f_30);
      return (u8) (frame.f_30[0] != 0);
    }
    handle = GT_LOAD_P(void, object2->f_0);
  }
  r4u_callee3_00257ad8(value, handle);
  return (u8) (1);
}
