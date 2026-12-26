/* GT PSP EBOOT 0x00334074 - leaf helper */
#include "p2r4_b12_00.h"
u32 gen_p2r4_b12_00_00334074(Arg0Object_e6c0eb *value)
{
  u32 word;
  u32 offset;
  word = 0;
  do
  {
    offset = word;
    if (((u32) ((value->s32_18 - value->s32_14) >> 4)) <= offset)
    {
      return 0xffffffff;
    }
    word = offset + 1;
  }
  while ((*((s8 *) ((((u8 *) GT_LOAD_P(void, value->voidptr_14)) + (offset * 0x10)) + 9))) != '\0');
  return offset;
}
