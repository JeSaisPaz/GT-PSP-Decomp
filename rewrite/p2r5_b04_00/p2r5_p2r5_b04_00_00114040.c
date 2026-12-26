/* GT PSP EBOOT 0x00114040 - leaf helper */
#include "p2r5_b04_00.h"
s32 p2r5_p2r5_b04_00_00114040(void *value, s32 value2)
{
  s32 offset;
  offset = FUN_001237b4(*((u32 *) (((value2 * 4) + value) + 8)));
  return offset + 0x10;
}
