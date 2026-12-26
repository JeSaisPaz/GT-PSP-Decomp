/* GT PSP EBOOT 0x0009f7b0 - leaf helper */
#include "p3_alclean_02.h"
u32 p3al_p3_alclean_02_0009f7b0(void *value, u32 value2, void *value3, u32 value4, void *value5)
{
  void *aux_ptr;
  aux_ptr = value + 0x270;
  FUN_000a7024(aux_ptr);
  FUN_000a6c74(aux_ptr, value3, value4);
  FUN_000a6ae8(aux_ptr, value5);
  FUN_000a6e08(aux_ptr, value2, value + 8);
  return 1;
}
