/* GT PSP EBOOT 0x001c8710 - leaf helper */
#include "p2r6_b07_00.h"
u32 p2r6_p2r6_b07_00_001c8710(void *value)
{
  Frame_001c8710 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x18, 4);
  FUN_001c8678(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  return FUN_00257ab8(value, frame.slot_20);
}
