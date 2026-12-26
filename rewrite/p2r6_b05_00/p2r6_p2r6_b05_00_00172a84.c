/* GT PSP EBOOT 0x00172a84 - leaf helper */
#include "p2r6_b05_00.h"
void p2r6_p2r6_b05_00_00172a84(void *value)
{
  Frame_00172a84 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x150, 4);
  FUN_00172830(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_00257ab8(value, frame.slot_20);
  return;
}
