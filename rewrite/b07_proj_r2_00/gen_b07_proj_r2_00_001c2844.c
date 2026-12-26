/* GT PSP EBOOT 0x001c2844 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c2844(u32 value)
{
  u32 result;
  result = FUN_2dd3_00257c20(0x260, 4);
  FUN_001c0590(result, value);
  return result;
}
