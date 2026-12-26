/* GT PSP EBOOT 0x001af96c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001af96c(Arg0Object_1250d0 *value, u32 *object2)
{
  u32 *aux_ptr;
  aux_ptr = (void *) (&value->s32_11c);
  if (aux_ptr != object2)
  {
    FUN_8cdc_00257ad8(aux_ptr, *object2);
  }
  if (value->s32_11c == 0)
  {
    return;
  }
  FUN_001b66cc(value->s32_11c, ((void *) value) + 0xe8);
  FUN_00278e50(value, aux_ptr);
  return;
}
