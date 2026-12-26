/* GT PSP EBOOT 0x000669a0 - leaf helper */
#include "p3_alclean_00.h"
u32 p3al_p3_alclean_00_000669a0(void *value, u32 value2)
{
  u32 word;
  word = 0;
  if (value2 < 8)
  {
    word = *((u32 *) (((value2 * 4) + value) + 0x24));
  }
  return word;
}
