/* GT PSP EBOOT 0x0017a6ac - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017a6ac(s32 value, s32 value2)
{
  FUN_0016a9f4(value, value2);
  if (value2 == 0)
  {
    return;
  }
  FUN_003815e0(value + 0x1e0, value2 + 0x1e0);
  FUN_0018049c(value + 0xf0, value2 + 0xf0);
  return;
}
