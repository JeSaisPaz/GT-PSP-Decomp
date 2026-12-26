/* GT PSP EBOOT 0x002ac22c - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_002ac22c(void *value, u32 value2_word)
{
  u16 value2 = (u16) value2_word;
  Frame_002ac22c frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x18, 4);
  FUN_002abbf8(aux_ptr, value2);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_b3b3_00272ab4(value, frame.slot_20);
  return;
}
