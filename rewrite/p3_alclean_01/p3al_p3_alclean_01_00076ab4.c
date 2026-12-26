/* GT PSP EBOOT 0x00076ab4 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_00076ab4(void *value, s32 value2, u32 value3)
{
  s32 offset;
  offset = *((s32 *) (((value2 * 0x38) + value) + 0x60));
  if (offset == 0)
  {
    return;
  }
  FUN_000a1974(offset + 8, value3);
  return;
}
