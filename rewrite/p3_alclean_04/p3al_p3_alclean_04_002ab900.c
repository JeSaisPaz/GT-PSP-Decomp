/* GT PSP EBOOT 0x002ab900 - leaf helper */
#include "p3_alclean_04.h"
u32 p3al_p3_alclean_04_002ab900(void *value, u32 value2, u32 value3)
{
  Frame_002ab900 frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x1c, 4);
  FUN_002ab838(aux_ptr, value2, value3);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) aux_ptr);
  return thunk_FUN_b3b3_00272ab4(value, frame.slot_30);
}
