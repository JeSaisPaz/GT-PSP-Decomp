/* GT PSP EBOOT 0x001e87bc - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e87bc(Arg0Object_92ab4c *value, u32 value2)
{
  void *aux_ptr;
  aux_ptr = GT_LOAD_P(void, value->voidptr_10);
  if (aux_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a3cd0);
  }
  FUN_0026dab8(aux_ptr, value2);
  value->s32_28 = value->s32_28 + 1;
  return;
}
