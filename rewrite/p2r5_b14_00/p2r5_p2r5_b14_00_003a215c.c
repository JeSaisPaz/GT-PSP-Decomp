/* GT PSP EBOOT 0x003a215c - leaf helper */
#include "p2r5_b14_00.h"
u32 p2r5_p2r5_b14_00_003a215c(void *value, s32 value2)
{
  return *((u32 *) ((value + (value2 * 4)) + 0xc));
}
