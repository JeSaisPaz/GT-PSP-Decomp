/* GT PSP EBOOT 0x000fcd94 - leaf helper */
#include "p2_b03_00.h"
Arg0Object_5f8e73 *gen_p2_b03_00_000fcd94(Arg0Object_5f8e73 *object, Arg1Object_988219 *value2, s32 *object3)
{
  u32 word;
  s32 offset;
  s32 delta;
  word = *((u32 *) ((((u8 *) GT_LOAD_P(void, value2->voidptr_88)) + ((*object3) * 0x14)) + 0x10));
  offset = value2->s32_a8;
  object->u32_0 = value2->u32_a0;
  delta = offset + ((word & 0xffffff) * 2);
  object->u32_8 = delta + ((word >> 0x18) * 2);
  object->u32_4 = delta;
  return object;
}
