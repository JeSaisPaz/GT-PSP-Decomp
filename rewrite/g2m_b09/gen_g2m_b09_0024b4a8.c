/* GT PSP EBOOT 0x0024b4a8 - leaf helper */
#include "g2m_b09.h"
u32 gen_g2m_b09_0024b4a8(Arg1Object_80885a *object, Arg1Object_80885a *object2)
{
  u32 word;
  word = 0xffffffff;
  if (((s32) ((u32) object2->u16_0)) <= ((s32) (object->u16_2 - 1)))
  {
    word = (u32) (((s32) (object2->u16_2 - 1)) < ((s32) ((u32) object->u16_0)));
  }
  return word;
}
