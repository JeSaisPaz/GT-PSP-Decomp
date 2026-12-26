/* GT PSP EBOOT 0x0017f0bc - leaf helper */
#include "p2r6_b05_00.h"
void p2r6_p2r6_b05_00_0017f0bc(void *value)
{
  Frame_0017f0bc frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x240, 4);
  FUN_0017eea8(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_00257ab8(value, frame.slot_20);
  return;
}
