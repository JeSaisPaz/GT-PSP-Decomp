/* GT PSP EBOOT 0x0008f260 - leaf helper */
#include "p3_alclean_01.h"
u32 p3al_p3_alclean_01_0008f260(void *value, s32 value2)
{
  return *((u32 *) (((value2 * 1000) + value) + 0x41c));
}
