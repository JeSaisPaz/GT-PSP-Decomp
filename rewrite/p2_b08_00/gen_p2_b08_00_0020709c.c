/* GT PSP EBOOT 0x0020709c - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020709c(u32 value, u32 value2)
{
  u32 result;
  result = FUN_001f5f7c(value2);
  FUN_00207050(value, result);
  return;
}
