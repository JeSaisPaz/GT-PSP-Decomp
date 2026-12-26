/* GT PSP EBOOT 0x002bed6c - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002bed6c(R5uObj_002bed6c_object *object)
{
  R5uFrame_002bed6c frame;
  s32 state;
  s32 offset;
  state = object->f_0;
  if ((-1) < state)
  {
    offset = object->f_8;
    frame.f_18 = 0;
    while (state = sceIoDread(state, frame.f_170), (-1) < state)
    {
      if (state == 0)
      {
        object->f_8 = offset;
        object->f_4 = offset;
        return 1;
      }
      state = object->f_0;
      offset = offset + 1;
    }

    object->f_4 = -1;
  }
  return 0;
}
