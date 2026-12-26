/* GT PSP EBOOT 0x003b4ee0 - leaf helper */
#include "p2r5_b14_01.h"
s32 p2r5_p2r5_b14_01_003b4ee0(void *value, s32 value2)
{
  return value2 + ((u32) (*((u16 *) (((value2 * 4) + value) + 4))));
}
