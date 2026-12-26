/* GT PSP EBOOT 0x002c9284 - leaf helper */
#include "p3_alclean_05.h"
u32 p3al_p3_alclean_05_002c9284(void *value, s32 value2)
{
  void *aux_ptr;
  u32 word;
  aux_ptr = (value + (value2 * 0xf0)) + 0x4a0;
  FUN_003304e0(aux_ptr);
  word = *((u32 *) (((value2 * 0xf0) + value) + 0x500));
  FUN_0033057c(aux_ptr);
  return word;
}
