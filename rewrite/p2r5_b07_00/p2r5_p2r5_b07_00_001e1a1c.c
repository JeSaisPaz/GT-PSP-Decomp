/* GT PSP EBOOT 0x001e1a1c - leaf helper */
#include "p2r5_b07_00.h"
u32 p2r5_p2r5_b07_00_001e1a1c(Arg0Object_4cd9f6 *value, s32 value2)
{
  return *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value) + (value->s32_180 * 0xc))) + 0x168)))) + (value2 * 4)));
}
