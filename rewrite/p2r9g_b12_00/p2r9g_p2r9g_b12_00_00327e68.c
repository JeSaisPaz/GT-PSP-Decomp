/* GT PSP EBOOT 0x00327e68 - leaf helper */
#include "p2r9g_b12_00.h"
u32 *p2r9g_p2r9g_b12_00_00327e68(Arg0Object_6fe7ba *value, u32 value2)
{
  u32 *aux_ptr;
  u32 state;
  aux_ptr = (void *) FUN_00327db8(value, value2);
  if (aux_ptr == 0)
  {
    state = FUN_00327a24(value);
    if (state < (value2 + 4))
    {
      return 0;
    }
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_3c);
    *aux_ptr = value2;
    value->u32_3c = (((s32) ((__INTPTR_TYPE__) aux_ptr)) + (value2 & 0xfffffffc)) + 4;
  }
  return aux_ptr;
}
