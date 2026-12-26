/* GT PSP EBOOT 0x001b5828 - leaf helper */
#include "p2r6_b06_00.h"
void p2r6_p2r6_b06_00_001b5828(void *value)
{
  Frame_001b5828 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x80, 4);
  FUN_001b532c(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_72f9_00257ab8(value, frame.slot_20);
  return;
}
