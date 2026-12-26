/* GT PSP EBOOT 0x0020fe20 - leaf helper */
#include "p2r6_b08_00.h"
u32 p2r6_p2r6_b08_00_0020fe20(void *value)
{
  Frame_0020fe20 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x7c0, 4);
  FUN_0020ec54(aux_ptr);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  return thunk_FUN_00257ab8(value, frame.slot_20);
}
