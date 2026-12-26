/* GT PSP EBOOT 0x00213b38 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00213b38(u32 value, u32 value2)
{
  s32 offset;
  u32 word;
  (void) value;
  offset = FUN_001630a0(value2);
  word = 2;
  if (1 < (offset - 2U))
  {
    word = 1;
  }
  return word;
}
