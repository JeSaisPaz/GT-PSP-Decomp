/* GT PSP EBOOT 0x0017a04c - leaf helper */
#include "p2r6_b05_00.h"
u32 p2r6_p2r6_b05_00_0017a04c(void *value, void *value2)
{
  Frame_0017a04c frame;
  void *aux_ptr;
  aux_ptr = FUN_00257c20(0x38, 4);
  FUN_0017976c(aux_ptr, value2);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_20)[0], (void *) aux_ptr);
  return thunk_FUN_b3b3_00272ab4(value, frame.slot_20);
}
