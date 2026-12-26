/* GT PSP EBOOT 0x003268e0 - leaf helper */
#include "p2_b12_00.h"
Arg0Object_3fedab *gen_p2_b12_00_003268e0(Arg0Object_3fedab *value)
{
  u8 *cursor;
  u32 *aux_ptr;
  cursor = GT_LOAD_P(void, value->voidptr_8);
  for (aux_ptr = GT_LOAD_P(void, value->voidptr_4); ((void *) aux_ptr) <= ((void *) (cursor + (-4))); aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4))
  {
    *aux_ptr = 0;
  }

  return value;
}
