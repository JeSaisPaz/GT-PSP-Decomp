/* GT PSP EBOOT 0x00173320 - leaf helper */
#include "b05_ui_01.h"
void *gen_b05_ui_01_00173320(Arg0Object_977685 *object)
{
  LocalView_b05_ui_01_00173320_ptr *object_ptr;
  s32 offset;
  offset = 0;
  object->s32_90 = object->s32_8c;
  object_ptr = (void *) object;
  do
  {
    offset = offset + 1;
    object_ptr->s32_ec = object_ptr->s32_94;
    object_ptr = ((void *) object_ptr) + 4;
  }
  while (offset != 0x16);
  return GT_LOAD_FN(Vcall_00173320_1, GT_LOAD_P(Vtable_00173320_object, object->ptr_0)->ptr_10c)(object);
}
