/* GT PSP EBOOT 0x001b1598 - leaf helper */
#include "p2r6_b06_00.h"
void p2r6_p2r6_b06_00_001b1598(void *value)
{
  Frame_001b1598 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0xa0, 4);
  FUN_001b1048(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_72f9_00257ab8(value, frame.slot_20);
  return;
}
