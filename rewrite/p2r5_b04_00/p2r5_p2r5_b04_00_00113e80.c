/* GT PSP EBOOT 0x00113e80 - leaf helper */
#include "p2r5_b04_00.h"
void p2r5_p2r5_b04_00_00113e80(void *value, u32 value2, u32 value3, s32 value4)
{
  (void) value2;
  (void) value3;
  FUN_00123550(*((u32 *) (((value4 * 4) + value) + 8)), value2, value3);
  return;
}
