/* GT PSP EBOOT 0x001f8670 - leaf helper */
#include "p2r6_b07_01.h"
void p2r6_p2r6_b07_01_001f8670(void *value)
{
  Frame_001f8670 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x120, 4);
  FUN_001f7954(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_00257ab8(value, frame.slot_20);
  return;
}
