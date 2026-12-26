/* GT PSP EBOOT 0x001ed07c - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001ed07c(Arg0Object_dcd9be *value, s32 value2, u32 *object3)
{
  u32 *aux_ptr;
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_20)) + (value2 * 4));
  if (aux_ptr == object3)
  {
    return;
  }
  FUN_8cdc_00257ad8(aux_ptr, *object3);
  return;
}
