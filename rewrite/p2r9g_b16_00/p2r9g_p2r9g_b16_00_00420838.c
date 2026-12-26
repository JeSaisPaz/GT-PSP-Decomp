/* GT PSP EBOOT 0x00420838 - leaf helper */
#include "p2r9g_b16_00.h"
void p2r9g_p2r9g_b16_00_00420838(u32 *object, u32 value2, u32 value3, u32 value4)
{
  void *aux_ptr;
  aux_ptr = (void *) FUN_00415348(value2, (s8) value3, value4);
  *object = (u32) ((__UINTPTR_TYPE__) aux_ptr);
  return;
}
