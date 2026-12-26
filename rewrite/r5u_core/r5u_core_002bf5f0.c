/* GT PSP EBOOT 0x002bf5f0 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002bf5f0(R5uObj_002bf5f0_object *object, R5uObj_002bf5f0_object2 *object2, s32 value3)
{
  s32 offset;
  object2->f_0 = 0;
  object2->f_8 = 0;
  object2->f_c = 0;
  object2->f_58 = 0;
  if ((object->f_0 < 0) && ((offset = r5u_callee_002bed10((R5uObj_002bed10_object *) object), offset == 0)))
  {
    return 0;
  }
  offset = object->f_8;
  if (value3 < offset)
  {
    offset = r5u_callee2_002bed10(object);
    if (offset == 0)
    {
      return 0;
    }
    offset = object->f_8;
  }
  if (offset < value3)
  {
    offset = r5u_callee_002bf570(object, value3 - offset);
    if (offset == 0)
      goto label_1;
    offset = object->f_0;
  }
  else
  {
    offset = object->f_0;
  }
  offset = sceIoDread(offset, object2);
  if ((-1) < offset)
  {
    if (offset == 0)
    {
      return 0;
    }
    object->f_8 = object->f_8 + 1;
    return 1;
  }
  label_1:
  r5u_callee2_002becdc(object);

  return 0;
}
