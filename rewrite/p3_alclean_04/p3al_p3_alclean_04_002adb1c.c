/* GT PSP EBOOT 0x002adb1c - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_002adb1c(void *value)
{
  Frame_002adb1c frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x18, 4);
  FUN_002ad37c(aux_ptr, 0);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_b3b3_00272ab4(value, frame.slot_20);
  return;
}
