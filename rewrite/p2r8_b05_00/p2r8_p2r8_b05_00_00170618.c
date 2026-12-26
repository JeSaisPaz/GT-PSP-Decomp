/* GT PSP EBOOT 0x00170618 - leaf helper */
#include "p2r8_b05_00.h"
void p2r8_p2r8_b05_00_00170618(Arg0Object_715818 *object, Arg1Object_0e669a *object2)
{
  u8 word;
  LocalView_p2r8_b05_00_00170618_tmp *object_ptr;
  s32 offset;
  s32 delta;
  s32 state;
  delta = 0;
  offset = 0;
  while (1)
  {
    state = GT_LOAD_FN(Vcall_00170618_1, GT_LOAD_P(Vtable_00170618_object, object->ptr_0)->ptr_1c8)(object);
    word = state <= offset;
    offset = offset + 1;
    if (word)
      break;
    object_ptr = (LocalView_p2r8_b05_00_00170618_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b05_00_00170618_tmp, object->ptr_a8)) + delta);
    object_ptr->f32_20 = object2->f32_0;
    delta = delta + 0x30;
    object_ptr->f32_24 = object2->f32_4;
  }

  return;
}
