/* GT PSP EBOOT 0x00204e98 - leaf helper */
#include "p2r6_b08_00.h"
void p2r6_p2r6_b08_00_00204e98(void *value)
{
  Frame_00204e98 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x1b0, 4);
  FUN_00204d14(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_00257ab8(value, frame.slot_20);
  return;
}
