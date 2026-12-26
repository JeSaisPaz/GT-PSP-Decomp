/* GT PSP EBOOT 0x001cc8b0 - leaf helper */
#include "p2r6_b07_00.h"
void p2r6_p2r6_b07_00_001cc8b0(void *value)
{
  Frame_001cc8b0 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x1d0, 4);
  FUN_001cc704(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_72f9_00257ab8(value, frame.slot_20);
  return;
}
