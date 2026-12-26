/* GT PSP EBOOT 0x001ed4d0 - leaf helper */
#include "p2r6_b07_00.h"
void p2r6_p2r6_b07_00_001ed4d0(void *value, u32 value2, u32 value3, void *value4)
{
  Frame_001ed4d0 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x2c, 4);
  FUN_001ed2c4(aux_ptr, value2, value3, value4);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) aux_ptr);
  thunk_FUN_72f9_00257ab8(value, frame.slot_30);
  return;
}
