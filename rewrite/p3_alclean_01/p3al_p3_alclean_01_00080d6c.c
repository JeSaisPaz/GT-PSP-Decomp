/* GT PSP EBOOT 0x00080d6c - leaf helper */
#include "p3_alclean_01.h"
u32 p3al_p3_alclean_01_00080d6c(void *value, u32 value2)
{
  if ((((s32) value2) < 0) || (0x3ff < ((s32) value2)))
  {
    return 0;
  }
  return ((*((s32 *) ((((((s32) value2) >> 5) * 4) + value) + 0x198))) >> (value2 & 0x1f)) & 1;
}
