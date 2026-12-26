/* GT PSP EBOOT 0x001ca1f4 - leaf helper */
#include "p2r5_b07_00.h"
u32 p2r5_p2r5_b07_00_001ca1f4(Arg0Object_beb1e5 *value, u32 value2)
{
  s32 word;
  s32 result;
  word = value->s32_178;
  result = FUN_001ca170(value, value2);
  return *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value) + (word * 0xc))) + 0x160)))) + (result * 4)));
}
