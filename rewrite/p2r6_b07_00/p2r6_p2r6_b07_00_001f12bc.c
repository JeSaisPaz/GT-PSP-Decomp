/* GT PSP EBOOT 0x001f12bc - leaf helper */
#include "p2r6_b07_00.h"
void p2r6_p2r6_b07_00_001f12bc(void *value, u32 value2)
{
  Frame_001f12bc frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x24, 4);
  FUN_001f11e4(aux_ptr, value2);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_72f9_00257ab8(value, frame.slot_20);
  return;
}
