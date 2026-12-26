/* GT PSP EBOOT 0x003eace8 - leaf helper */
#include "p2r9g_b15_00.h"
void *p2r9g_p2r9g_b15_00_003eace8(u32 *object, u32 value2, u32 value3, u32 value4)
{
  void *aux_ptr;
  aux_ptr = (void *) FUN_003eac3c(value2, value3, value4);
  *object = (u32) ((__UINTPTR_TYPE__) aux_ptr);
  return aux_ptr;
}
