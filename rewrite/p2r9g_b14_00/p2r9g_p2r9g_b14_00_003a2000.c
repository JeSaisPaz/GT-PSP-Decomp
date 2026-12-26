/* GT PSP EBOOT 0x003a2000 - leaf helper */
#include "p2r9g_b14_00.h"
u32 p2r9g_p2r9g_b14_00_003a2000(Arg0Object_f6990b *value, FnPtr_003a2000_object2 object2)
{
  void *aux_ptr;
  if ((value->u16_e & 1) == 0)
  {
    aux_ptr = (void *) FUN_002f402c(value);
    aux_ptr = (void *) ((__INTPTR_TYPE__) (*object2)(aux_ptr));
    aux_ptr = (void *) FUN_002f3ff8(value, aux_ptr);
    return (u32) ((__UINTPTR_TYPE__) aux_ptr);
  }
  return value->u32_68;
}
