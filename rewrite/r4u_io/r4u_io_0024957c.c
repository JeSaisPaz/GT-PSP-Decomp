/* GT PSP EBOOT 0x0024957c - leaf helper */
#include "r4u_io.h"

void r4u_io_0024957c(R4uObj_0024957c_value *value, s8 *object2)
{
  R4uFrame_0024957c frame;
  s8 *cursor;
  s8 *handle;
  s32 state;
  if (object2 != 0)
  {
    handle = 0;
    value->f_20_u32 = 0x3f800000;
    value->f_24_u32 = 0x3f800000;
    cursor = object2;
    while (1)
    {
      if ((*cursor) == '\0')
        break;
      if ((*cursor) == '*')
      {
        frame.f_80 = 100;
        if (handle == 0)
        {
          handle = cursor;
        }
        cursor = r4u_callee_00248d7c(cursor + 1, &frame.f_80);
        frame.f_7c = frame.f_80;
        if ((*cursor) == ',')
        {
          cursor = r4u_callee_00248d7c(cursor + 1, &frame.f_7c);
        }
        value->f_20 = ((float) frame.f_80) * 0.01f;
        value->f_24 = ((float) frame.f_7c) * 0.01f;
      }
      else
      {
        cursor = cursor + 1;
      }
    }

    state = handle - object2;
    if (handle == 0)
    {
      r4u_callee_00248dd8(value, object2);
    }
    else
      if (state < 0x3f)
    {
      r4u_callee2_00375a88(frame.f_78, object2, state);
      frame.f_78[state] = 0;
      r4u_callee_00248dd8(value, frame.f_78);
    }
  }
  return;
}
