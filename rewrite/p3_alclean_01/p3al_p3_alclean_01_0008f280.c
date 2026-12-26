/* GT PSP EBOOT 0x0008f280 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_0008f280(void *value, s32 value2, u32 value3)
{
  *((u32 *) (((value2 * 1000) + value) + 0x41c)) = value3;
  return;
}
