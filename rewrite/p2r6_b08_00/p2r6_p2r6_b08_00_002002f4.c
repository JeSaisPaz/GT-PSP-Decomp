/* GT PSP EBOOT 0x002002f4 - leaf helper */
#include "p2r6_b08_00.h"
void p2r6_p2r6_b08_00_002002f4(void *value, u32 value2)
{
  Frame_002002f4 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x40, 4);
  FUN_001ffbb8(aux_ptr, value2);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_b3b3_00272ab4(value, frame.slot_20);
  return;
}
