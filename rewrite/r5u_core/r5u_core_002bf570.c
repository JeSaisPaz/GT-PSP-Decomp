/* GT PSP EBOOT 0x002bf570 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002bf570(R5uObj_002bf570_object *object, s32 value2)
{
  R5uFrame_002bf570 frame;
  s32 state;
  s32 offset;
  state = object->f_0;
  if ((-1) < state)
  {
    frame.f_18 = 0;
    offset = 0;
    if (value2 < 1)
    {
      return 1;
    }
    while (1)
    {
      state = sceIoDread(state, frame.f_170);
      offset = offset + 1;
      object->f_8 = object->f_8 + 1;
      if (state < 1)
        break;
      if (value2 == offset)
      {
        return 1;
      }
      state = object->f_0;
    }

  }
  return 0;
}
