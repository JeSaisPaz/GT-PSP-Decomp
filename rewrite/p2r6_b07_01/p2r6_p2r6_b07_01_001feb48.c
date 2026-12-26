/* GT PSP EBOOT 0x001feb48 - leaf helper */
#include "p2r6_b07_01.h"
void p2r6_p2r6_b07_01_001feb48(void *value)
{
  Frame_001feb48 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x120, 4);
  FUN_001fea24(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_00257ab8(value, frame.slot_20);
  return;
}
