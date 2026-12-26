/* GT PSP EBOOT 0x001f5ca8 - leaf helper */
#include "b07_proj_03.h"
s32 gen_b07_proj_03_001f5ca8(s32 value)
{
  s32 *aux_ptr;
  aux_ptr = FUN_001f5bfc();
  return (*aux_ptr) + (value * 0xc);
}
