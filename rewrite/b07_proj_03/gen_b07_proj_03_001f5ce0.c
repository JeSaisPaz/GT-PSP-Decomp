/* GT PSP EBOOT 0x001f5ce0 - leaf helper */
#include "b07_proj_03.h"
s32 gen_b07_proj_03_001f5ce0(void)
{
  LocalView_b07_proj_03_001f5ce0_ptr *object_ptr;
  object_ptr = FUN_001f5bfc();
  return ((s32) ((u32) ((object_ptr->s32_4 - object_ptr->s32_0) >> 2) * 0xaaaaaaabu));
}
