/* GT PSP EBOOT 0x001da9b0 - leaf helper */
#include "p2r6_b07_00.h"
void p2r6_p2r6_b07_00_001da9b0(void *value)
{
  Frame_001da9b0 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x1c0, 4);
  FUN_001da7d4(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_72f9_00257ab8(value, frame.slot_20);
  return;
}
