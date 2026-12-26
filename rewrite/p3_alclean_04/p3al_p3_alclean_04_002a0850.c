/* GT PSP EBOOT 0x002a0850 - leaf helper */
#include "p3_alclean_04.h"
void *p3al_p3_alclean_04_002a0850(void *value, Arg1Object_9eba0d *object2)
{
  Frame_002a0850 frame;
  void *cursor;
  void *aux_ptr;
  void *temp_ptr;
  temp_ptr = GT_LOAD_P(void, object2->voidptr_0);
  if ((*((s32 *) (((u8 *) temp_ptr) + (-0xc)))) == 0)
  {
    FUN_af41_00384f44(value, object2);
  }
  else
  {
    cursor = FUN_003789e4(temp_ptr, 0x2f);
    aux_ptr = cursor + 1;
    if (cursor == 0)
    {
      aux_ptr = temp_ptr;
    }
    FUN_0043_00377b6c(frame.slot_41f, aux_ptr);
    FUN_2b5e_00381eb8(value, frame.slot_41f, &frame.slot_420);
  }
  return value;
}
