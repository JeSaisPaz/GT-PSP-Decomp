/* GT PSP EBOOT 0x001f6f9c - leaf helper */
#include "b07_proj_03.h"
void *gen_b07_proj_03_001f6f9c(void *value, void *value2)
{
  u32 result;
  result = FUN_dcc1_001f6ec0(value2);
  FUN_001f5ed4(value, result);
  return value;
}
