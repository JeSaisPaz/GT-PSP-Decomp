/* GT PSP EBOOT 0x002bf6e0 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002bf6e0(R5uObj_002bf6e0_object *object, s8 *object2)
{
  s32 state;
  u32 word;
  if ((-1) < object->f_0)
  {
    r5u_callee_002becdc(object);
  }
  if (((object2 == 0) || ((*object2) == '\0')) || ((state = r5u_callee_0030ab48(object2, &object->f_c, 0x180), state == 0)))
  {
    word = 0;
  }
  else
  {
    state = sceIoDopen(&object->f_c);
    object->f_4 = -1;
    word = 1;
    object->f_0 = state;
    object->f_8 = 0;
    if (state < 0)
    {
      word = 0;
      object->f_c = 0;
    }
  }
  return word;
}
