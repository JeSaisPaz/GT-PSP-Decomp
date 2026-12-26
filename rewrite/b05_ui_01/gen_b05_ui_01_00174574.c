/* GT PSP EBOOT 0x00174574 - leaf helper */
#include "b05_ui_01.h"
s32 gen_b05_ui_01_00174574(Arg0Object_425736 *value)
{
  LocalView_b05_ui_01_00174574_ptr *object_ptr;
  s32 offset;
  s32 delta;
  object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00174574_ptr, value->ptr_18c);
  delta = 0;
  if (((void *) object_ptr) != ((void *) (&value->ptr_18c)))
  {
    delta = 0;
    do
    {
      object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00174574_ptr, object_ptr->ptr_0);
      delta = delta + 1;
    }
    while (((void *) (&value->ptr_18c)) != object_ptr);
  }
  offset = 0;
  for (object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00174574_ptr, value->ptr_184); ((void *) object_ptr) != ((void *) (&value->ptr_184)); object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00174574_ptr, object_ptr->ptr_0))
  {
    offset = offset + 1;
  }

  return offset + delta;
}
