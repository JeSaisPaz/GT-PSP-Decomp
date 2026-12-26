/* GT PSP EBOOT 0x001f8ed0 - leaf helper */
#include "p2r6_b07_01.h"
void p2r6_p2r6_b07_01_001f8ed0(void *value, u32 value2)
{
  Frame_001f8ed0 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x6c, 4);
  FUN_001f8d60(aux_ptr, value2);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_00257ab8(value, frame.slot_20);
  return;
}
