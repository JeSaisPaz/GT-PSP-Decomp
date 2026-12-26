/* GT PSP EBOOT 0x0020e8fc - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020e8fc(Arg0Object_b26aa0 *object)
{
  u32 offset;
  offset = object->s32_8 + object->s32_c;
  object->s32_0 = object->s32_0 + 1;
  object->s32_8 = offset;
  if (((u32) object->s32_10) <= offset)
  {
    object->s32_8 = offset - object->s32_10;
    object->s32_4 = object->s32_4 + 1;
  }
  return;
}
