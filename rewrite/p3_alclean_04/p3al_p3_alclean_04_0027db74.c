/* GT PSP EBOOT 0x0027db74 - leaf helper */
#include "p3_alclean_04.h"
u32 p3al_p3_alclean_04_0027db74(u32 value, void *value2, void *object3)
{
  Frame_0027db74 frame;
  u8 *cursor;
  s32 *aux_ptr;
  aux_ptr = (void *) frame.slot_20;
  FUN_0027d8a0(frame.slot_20, value2, object3);
  if (((u32 *) frame.slot_20)[0] != 0)
  {
    cursor = FUN_00425370(value2 + 0x14, frame.slot_20);
    aux_ptr = (void *) (cursor + 0x14);
    if ((value2 + 0x18) != cursor)
    {
      thunk_FUN_5ca4_00272abc(value, (void *) aux_ptr);
      goto label_1;
    }
  }
  FUN_650c_00272aa0(value, aux_ptr);
  label_1:
  FUN_73c9_002579ec(frame.slot_20);

  return value;
}
