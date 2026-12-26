/* GT PSP EBOOT 0x00217fd0 - leaf helper */
#include "p2r6_b08_00.h"
void p2r6_p2r6_b08_00_00217fd0(void *value)
{
  Frame_00217fd0 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x1c, 4);
  FUN_00217f20(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_b3b3_00272ab4(value, frame.slot_20);
  return;
}
