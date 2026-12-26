/* GT PSP EBOOT 0x001f6f78 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f6f78(u32 value1, void *object2)
{
  u8 result;
  result = FUN_001f6eec(value1, object2);
  return (u8) (result ^ 1);
}
