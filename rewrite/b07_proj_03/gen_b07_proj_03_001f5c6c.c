/* GT PSP EBOOT 0x001f5c6c - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f5c6c(s32 value)
{
  LocalView_b07_proj_03_001f5c6c_ptr *object_ptr;
  object_ptr = FUN_001f5bfc();
  return *((u32 *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (value * 0xc)));
}
