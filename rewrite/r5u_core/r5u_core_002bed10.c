/* GT PSP EBOOT 0x002bed10 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002bed10(R5uObj_002bed10_object *object)
{
  s32 state;
  if ((-1) < object->f_0)
  {
    r5u_callee_002becdc(object);
  }
  state = sceIoDopen(&object->f_c);
  object->f_0 = state;
  object->f_8 = 0;
  if ((-1) >= state)
  {
    object->f_4 = -1;
    object->f_c = 0;
  }
  return (u8) ((-1) < state);
}
