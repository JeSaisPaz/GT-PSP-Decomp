/* GT PSP EBOOT 0x004153ec - leaf helper */
#include "p2r9g_b16_00.h"
void p2r9g_p2r9g_b16_00_004153ec(u32 *object, u32 value2, u32 value3, u32 value4)
{
  void *aux_ptr;
  /* the original sign-extends the incoming byte itself (seb a1,a2) */
  aux_ptr = (void *) FUN_00415348(value2, (s32) (s8) value3, value4);
  *object = (u32) ((__UINTPTR_TYPE__) aux_ptr);
  return;
}
