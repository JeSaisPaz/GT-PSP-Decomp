/* GT PSP EBOOT 0x001f5f7c - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f5f7c(void *value)
{
  u32 word;
  LocalView_b07_proj_03_001f5f7c_tmp2 *object_ptr;
  void *cursor;
  u8 *aux_ptr;
  aux_ptr = FUN_001f5e54();
  object_ptr = FUN_00409a48(aux_ptr, value);
  cursor = FUN_001f5e54();
  aux_ptr = 0;
  word = 0;
  if ((cursor + 4) != object_ptr)
  {
    word = object_ptr->u32_14;
  }
  return word;
}
