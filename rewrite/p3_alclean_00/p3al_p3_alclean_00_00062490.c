/* GT PSP EBOOT 0x00062490 - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_00062490(void *value, u32 value2)
{
  if (((-1) < ((s32) value2)) && (value2 < 0x40))
  {
    *((u32 *) (((value2 * 4) + value) + 4)) = 0xffffffff;
  }
  return;
}
