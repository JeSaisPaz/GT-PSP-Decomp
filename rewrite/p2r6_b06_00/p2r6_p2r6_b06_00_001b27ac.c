/* GT PSP EBOOT 0x001b27ac - leaf helper */
#include "p2r6_b06_00.h"
void p2r6_p2r6_b06_00_001b27ac(void *value)
{
  Frame_001b27ac frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x180, 4);
  FUN_001b2698(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  thunk_FUN_72f9_00257ab8(value, frame.slot_20);
  return;
}
