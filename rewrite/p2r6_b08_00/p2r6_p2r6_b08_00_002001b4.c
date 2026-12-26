/* GT PSP EBOOT 0x002001b4 - leaf helper */
#include "p2r6_b08_00.h"
u32 p2r6_p2r6_b08_00_002001b4(void *value)
{
  Frame_002001b4 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x40, 4);
  FUN_001ffb64(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  return thunk_FUN_b3b3_00272ab4(value, frame.slot_20);
}
