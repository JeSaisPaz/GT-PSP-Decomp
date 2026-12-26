/* GT PSP EBOOT 0x002f32a4 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002f32a4(Arg0Object_ce54d7 *object)
{
  s32 state;
  state = object->s32_0;
  if (state == 0)
  {
    object->s32_1c = 0;
  }
  else
    if ((-1) < ((s8) object->u8_8))
  {
    if (object->u8_b == '\0')
    {
      state = FUN_0034e7b4(0x88eb, object->s32_4, state);
      object->s32_1c = state;
      object->u8_8 = object->u8_8 | 0x80;
    }
    else
    {
      state = FUN_0034e814(0x88eb, object->s32_4, state);
      object->s32_1c = state;
    }
  }
  return;
}
