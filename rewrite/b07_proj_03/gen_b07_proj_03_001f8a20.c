/* GT PSP EBOOT 0x001f8a20 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f8a20(s32 value, s32 value2)
{
  FUN_001b91e0(value, value2);
  if (value2 == 0)
  {
    return;
  }
  FUN_003815e0(value + 100, value2 + 100);
  return;
}
