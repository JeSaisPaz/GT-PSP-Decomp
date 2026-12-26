/* GT PSP EBOOT 0x000ff2fc - leaf helper */
#include "p2_b03_01.h"
Arg0Object_5f8e73 *gen_p2_b03_01_000ff2fc(Arg0Object_5f8e73 *object, Arg1Object_0cb6f6 *value2, s32 *object3)
{
  u32 word;
  s32 offset;
  s32 delta;
  word = *((u32 *) ((((u8 *) GT_LOAD_P(void, value2->voidptr_78)) + ((*object3) * 0xc)) + 8));
  offset = value2->s32_8c;
  object->u32_0 = value2->u32_84;
  delta = offset + ((word & 0xffffff) * 2);
  object->u32_8 = delta + ((word >> 0x18) * 2);
  object->u32_4 = delta;
  return object;
}
